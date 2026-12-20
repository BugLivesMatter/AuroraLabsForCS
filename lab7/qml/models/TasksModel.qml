import QtQuick 2.0

ListModel {
    // Сигнал об изменении списка задач
    signal changed()

    property bool loading: false
    property string lastError: ""

    // Запрашивает актуальный список задач с сервера.
    function reload() {
        loading = true
        lastError = ""
        taskClient.fetchTasks()
    }

    // Заменяет содержимое модели ответом сервера.
    function applyTasks(data) {
        var items
        try {
            items = JSON.parse(data)
        } catch (error) {
            fail(qsTr("Некорректный ответ сервера"))
            return
        }

        if (!Array.isArray(items)) {
            fail(qsTr("Некорректный ответ сервера"))
            return
        }

        clear()
        for (var i = 0; i < items.length; ++i) {
            var item = items[i]
            if (typeof item.text !== "string" || item.text.length === 0)
                continue

            append({ "id": item.id, "text": item.text, "done": item.done === true })
        }

        loading = false
        lastError = ""
        changed()
    }

    function fail(message) {
        loading = false
        lastError = message
    }

    function addTask(text) {
        if (text.length === 0)
            return

        loading = true
        taskClient.addTask(text)
    }

    function updateTask(id, text, done) {
        loading = true
        taskClient.updateTask(id, text, done)
    }

    function setTaskDone(id, done) {
        loading = true
        taskClient.setTaskDone(id, done)
    }

    function removeTask(id) {
        loading = true
        taskClient.removeTask(id)
    }

    function removeDone() {
        loading = true
        taskClient.removeDone()
    }
}
