import React, { useEffect, useState } from 'react'
import { createRoot } from 'react-dom/client'

const storageKey = 'todo.tasks'

function loadTasks() {
  try {
    const tasks = JSON.parse(localStorage.getItem(storageKey))
    return Array.isArray(tasks) ? tasks : []
  } catch {
    return []
  }
}

function App() {
  const [tasks, setTasks] = useState(loadTasks)
  const [title, setTitle] = useState('')
  const [saveFailed, setSaveFailed] = useState(false)

  useEffect(() => {
    try {
      localStorage.setItem(storageKey, JSON.stringify(tasks))
      setSaveFailed(false)
    } catch {
      setSaveFailed(true)
    }
  }, [tasks])

  function addTask(event) {
    event.preventDefault()
    const name = title.trim()
    if (!name) return

    const task = { id: crypto.randomUUID(), name, done: false }
    setTasks(current => [...current, task])
    setTitle('')
  }

  return (
    <main>
      <h1>Lista zadań</h1>
      <form onSubmit={addTask}>
        <label htmlFor="task">Nowe zadanie</label>
        <div className="entry">
          <input id="task" value={title} onChange={event => setTitle(event.target.value)} />
          <button type="submit" disabled={!title.trim()}>Dodaj</button>
        </div>
      </form>
      {saveFailed && <p role="status">Przeglądarka nie może zapisać zadań.</p>}
      {tasks.length === 0 && <p>Brak zadań.</p>}
      <ul>
        {tasks.map(task => (
          <li key={task.id}>
            <label className={task.done ? 'completed' : undefined}>
              <input
                type="checkbox"
                checked={task.done}
                onChange={event => {
                  const done = event.target.checked
                  setTasks(current => current.map(item => item.id === task.id ? { ...item, done } : item))
                }}
              />
              <span>{task.name}</span>
            </label>
            <button type="button" className="remove" aria-label={`Usuń zadanie: ${task.name}`}
              onClick={() => setTasks(current => current.filter(item => item.id !== task.id))}>
              Usuń
            </button>
          </li>
        ))}
      </ul>
    </main>
  )
}

const root = createRoot(document.getElementById('root'))
if (['/qt', '/qt/'].includes(location.pathname)) {
  import('./qt.jsx').then(({ default: QtLesson }) => root.render(<QtLesson />))
} else {
  import('./styles.css').then(() => root.render(<App />))
}
