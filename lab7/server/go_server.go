package main

import (
	"database/sql"
	"encoding/json"
	"errors"
	"io"
	"log"
	"net/http"
	"strconv"
	"strings"
	"time"

	_ "github.com/mattn/go-sqlite3"
)

type Task struct {
	ID   int64  `json:"id"`
	Text string `json:"text"`
	Done bool   `json:"done"`
}

type taskChanges struct {
	Text *string `json:"text"`
	Done *bool   `json:"done"`
}

type taskServer struct {
	db *sql.DB
}

func main() {
	db, err := sql.Open("sqlite3", "tasks.db?_busy_timeout=5000")
	if err != nil {
		log.Fatal(err)
	}
	defer db.Close()
	db.SetMaxOpenConns(1)

	_, err = db.Exec(`CREATE TABLE IF NOT EXISTS tasks (
		id INTEGER PRIMARY KEY AUTOINCREMENT,
		text TEXT NOT NULL,
		done INTEGER NOT NULL DEFAULT 0
	)`)
	if err != nil {
		log.Fatal(err)
	}

	tasks := taskServer{db: db}
	mux := http.NewServeMux()
	mux.HandleFunc("GET /tasks", tasks.getTasks)
	mux.HandleFunc("POST /tasks", tasks.addTask)
	mux.HandleFunc("PATCH /tasks/{id}", tasks.updateTask)
	mux.HandleFunc("DELETE /tasks/{id}", tasks.deleteTask)
	mux.HandleFunc("DELETE /tasks/done", tasks.deleteDoneTasks)

	server := http.Server{
		Addr:         ":8080",
		Handler:      mux,
		ReadTimeout:  10 * time.Second,
		WriteTimeout: 10 * time.Second,
	}
	log.Println("Сервер задач слушает порт 8080")
	if err := server.ListenAndServe(); err != nil {
		log.Print(err)
	}
}

func (s taskServer) getTasks(w http.ResponseWriter, r *http.Request) {
	rows, err := s.db.QueryContext(r.Context(), "SELECT id, text, done FROM tasks ORDER BY id")
	if err != nil {
		databaseError(w, err)
		return
	}
	defer rows.Close()

	tasks := []Task{}
	for rows.Next() {
		var task Task
		if err := rows.Scan(&task.ID, &task.Text, &task.Done); err != nil {
			databaseError(w, err)
			return
		}
		tasks = append(tasks, task)
	}
	if err := rows.Err(); err != nil {
		databaseError(w, err)
		return
	}
	writeJSON(w, http.StatusOK, tasks)
}

func (s taskServer) addTask(w http.ResponseWriter, r *http.Request) {
	changes, ok := readChanges(w, r)
	if !ok {
		return
	}
	if changes.Text == nil {
		writeError(w, http.StatusBadRequest, "text is required")
		return
	}

	task := Task{Text: *changes.Text}
	result, err := s.db.ExecContext(r.Context(), "INSERT INTO tasks (text, done) VALUES (?, 0)", task.Text)
	if err != nil {
		databaseError(w, err)
		return
	}
	task.ID, err = result.LastInsertId()
	if err != nil {
		databaseError(w, err)
		return
	}
	writeJSON(w, http.StatusCreated, task)
}

func (s taskServer) updateTask(w http.ResponseWriter, r *http.Request) {
	id, ok := readID(w, r)
	if !ok {
		return
	}
	changes, ok := readChanges(w, r)
	if !ok {
		return
	}

	var task Task
	err := s.db.QueryRowContext(r.Context(), `
		UPDATE tasks
		SET text = COALESCE(?, text), done = COALESCE(?, done)
		WHERE id = ?
		RETURNING id, text, done
	`, changes.Text, changes.Done, id).Scan(&task.ID, &task.Text, &task.Done)
	if errors.Is(err, sql.ErrNoRows) {
		writeError(w, http.StatusNotFound, "task not found")
		return
	}
	if err != nil {
		databaseError(w, err)
		return
	}
	writeJSON(w, http.StatusOK, task)
}

func (s taskServer) deleteTask(w http.ResponseWriter, r *http.Request) {
	id, ok := readID(w, r)
	if !ok {
		return
	}
	result, err := s.db.ExecContext(r.Context(), "DELETE FROM tasks WHERE id = ?", id)
	if err != nil {
		databaseError(w, err)
		return
	}
	deleted, err := result.RowsAffected()
	if err != nil {
		databaseError(w, err)
		return
	}
	if deleted == 0 {
		writeError(w, http.StatusNotFound, "task not found")
		return
	}
	w.WriteHeader(http.StatusNoContent)
}

func (s taskServer) deleteDoneTasks(w http.ResponseWriter, r *http.Request) {
	if _, err := s.db.ExecContext(r.Context(), "DELETE FROM tasks WHERE done = 1"); err != nil {
		databaseError(w, err)
		return
	}
	w.WriteHeader(http.StatusNoContent)
}

func readID(w http.ResponseWriter, r *http.Request) (int64, bool) {
	id, err := strconv.ParseInt(r.PathValue("id"), 10, 64)
	if err != nil || id <= 0 {
		writeError(w, http.StatusNotFound, "task not found")
		return 0, false
	}
	return id, true
}

func readChanges(w http.ResponseWriter, r *http.Request) (*taskChanges, bool) {
	decoder := json.NewDecoder(http.MaxBytesReader(w, r.Body, 1<<20))
	var changes *taskChanges
	if err := decoder.Decode(&changes); err != nil || changes == nil || decoder.Decode(new(any)) != io.EOF {
		writeError(w, http.StatusBadRequest, "invalid json")
		return nil, false
	}
	if changes.Text != nil {
		text := strings.TrimSpace(*changes.Text)
		if text == "" {
			writeError(w, http.StatusBadRequest, "text is required")
			return nil, false
		}
		changes.Text = &text
	}
	return changes, true
}

func databaseError(w http.ResponseWriter, err error) {
	log.Printf("Ошибка SQLite: %v", err)
	writeError(w, http.StatusInternalServerError, "database error")
}

func writeError(w http.ResponseWriter, status int, message string) {
	writeJSON(w, status, map[string]string{"error": message})
}

func writeJSON(w http.ResponseWriter, status int, value any) {
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	w.WriteHeader(status)
	if err := json.NewEncoder(w).Encode(value); err != nil {
		log.Printf("Ошибка записи ответа: %v", err)
	}
}
