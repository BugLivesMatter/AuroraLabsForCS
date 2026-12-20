package main

import (
	"encoding/json"
	"fmt"
	"io"
	"log"
	"net"
	"net/http"
	"strings"
	"sync"
	"time"
)

type pushServer struct {
	mu          sync.Mutex
	subscribers map[chan []byte]struct{}
}

func main() {
	push := pushServer{subscribers: make(map[chan []byte]struct{})}
	mux := http.NewServeMux()
	mux.HandleFunc("GET /events", push.subscribe)
	mux.HandleFunc("POST /push", push.publish)

	server := http.Server{
		Addr:              ":8081",
		Handler:           mux,
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       5 * time.Second,
	}
	log.Println("Сервер уведомлений слушает порт 8081")
	log.Fatal(server.ListenAndServe())
}

func (s *pushServer) subscribe(w http.ResponseWriter, r *http.Request) {
	messages := make(chan []byte, 8)
	s.mu.Lock()
	s.subscribers[messages] = struct{}{}
	s.mu.Unlock()
	defer func() {
		s.mu.Lock()
		delete(s.subscribers, messages)
		s.mu.Unlock()
	}()

	w.Header().Set("Content-Type", "text/event-stream; charset=utf-8")
	w.Header().Set("Cache-Control", "no-cache")
	if !writeEvent(w, ": connected\n\n") {
		return
	}

	heartbeat := time.NewTicker(15 * time.Second)
	defer heartbeat.Stop()

	for {
		select {
		case <-r.Context().Done():
			return
		case message := <-messages:
			if !writeEvent(w, fmt.Sprintf("data: %s\n\n", message)) {
				return
			}
		case <-heartbeat.C:
			if !writeEvent(w, ": keepalive\n\n") {
				return
			}
		}
	}
}

func (s *pushServer) publish(w http.ResponseWriter, r *http.Request) {
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	if err != nil || !net.ParseIP(host).IsLoopback() {
		http.Error(w, "send from the server computer", http.StatusForbidden)
		return
	}

	var message struct {
		Text string `json:"text"`
	}
	decoder := json.NewDecoder(http.MaxBytesReader(w, r.Body, 4096))
	if err := decoder.Decode(&message); err != nil || decoder.Decode(new(any)) != io.EOF {
		http.Error(w, "invalid json", http.StatusBadRequest)
		return
	}
	message.Text = strings.TrimSpace(message.Text)
	if message.Text == "" || len(message.Text) > 512 {
		http.Error(w, "text must contain 1 to 512 bytes", http.StatusBadRequest)
		return
	}

	payload, err := json.Marshal(message)
	if err != nil {
		http.Error(w, "could not encode message", http.StatusInternalServerError)
		return
	}

	queued := 0
	s.mu.Lock()
	for subscriber := range s.subscribers {
		select {
		case subscriber <- payload:
			queued++
		default:
		}
	}
	s.mu.Unlock()

	w.Header().Set("Content-Type", "application/json")
	fmt.Fprintf(w, "{\"queued\":%d}\n", queued)
}

func writeEvent(w http.ResponseWriter, event string) bool {
	controller := http.NewResponseController(w)
	if err := controller.SetWriteDeadline(time.Now().Add(5 * time.Second)); err != nil {
		return false
	}
	defer controller.SetWriteDeadline(time.Time{})

	_, err := io.WriteString(w, event)
	return err == nil && controller.Flush() == nil
}
