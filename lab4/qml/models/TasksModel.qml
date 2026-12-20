import QtQuick 2.0

ListModel {
    // Сигнал об изменении списка задач
    signal changed()

    function addTask(text) {
        append({ "text": text, "done": false })
        changed()
    }

    function setTaskText(index, text) {
        if (index < 0 || index >= count)
            return

        setProperty(index, "text", text)
        changed()
    }

    function setTaskDone(index, done) {
        if (index < 0 || index >= count)
            return

        setProperty(index, "done", done)
        changed()
    }

    function removeTask(index) {
        if (index < 0 || index >= count)
            return

        remove(index)
        changed()
    }

    function removeDone() {
        for (var i = count - 1; i >= 0; --i) {
            if (get(i).done)
                remove(i)
        }
        changed()
    }
}
