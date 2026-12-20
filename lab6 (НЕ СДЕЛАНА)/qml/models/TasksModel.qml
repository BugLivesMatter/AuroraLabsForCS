import QtQuick 2.0

ListModel {
    // Сигнал об изменении списка задач
    signal changed()

    Component.onCompleted: load()

    // Читает задачи из файла при запуске приложения.
    function load() {
        var data = taskDatabase.load()
        if (data.length === 0)
            return

        var items
        try {
            items = JSON.parse(data)
        } catch (error) {
            return
        }

        if (!Array.isArray(items))
            return

        clear()
        for (var i = 0; i < items.length; ++i) {
            var item = items[i]
            if (typeof item.text !== "string" || item.text.length === 0)
                continue

            append({ "text": item.text, "done": item.done === true })
        }
        changed()
    }

    // Сохраняет текущее состояние списка в файл.
    function save() {
        taskDatabase.save(JSON.stringify(toArray()))
    }

    function toArray() {
        var items = []
        for (var i = 0; i < count; ++i) {
            var task = get(i)
            items.push({ "text": task.text, "done": task.done })
        }
        return items
    }

    function addTask(text) {
        append({ "text": text, "done": false })
        changed()
        save()
    }

    function setTaskText(index, text) {
        if (index < 0 || index >= count)
            return

        setProperty(index, "text", text)
        changed()
        save()
    }

    function setTaskDone(index, done) {
        if (index < 0 || index >= count)
            return

        setProperty(index, "done", done)
        changed()
        save()
    }

    function removeTask(index) {
        if (index < 0 || index >= count)
            return

        remove(index)
        changed()
        save()
    }

    function removeDone() {
        for (var i = count - 1; i >= 0; --i) {
            if (get(i).done)
                remove(i)
        }
        changed()
        save()
    }
}
