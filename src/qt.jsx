import React, { useEffect, useRef, useState } from 'react'
import * as monaco from 'monaco-editor/esm/vs/editor/editor.api'
import 'monaco-editor/esm/vs/basic-languages/cpp/cpp.contribution'
import EditorWorker from 'monaco-editor/esm/vs/editor/editor.worker?worker'
import { lessons } from './lessons.jsx'
import './qt.css'

self.MonacoEnvironment = { getWorker: () => new EditorWorker() }

const phases = {
  idle: 'Gotowy do kompilacji', queued: 'W kolejce', building: 'Kompilowanie…',
  succeeded: 'Skompilowano', failed: 'Błąd',
}

async function request(path, options) {
  const response = await fetch(path, options)
  if (!response.headers.get('content-type')?.includes('application/json')) {
    throw new Error('API kompilacji jest niedostępne. Sprawdź, czy serwer działa.')
  }
  const data = await response.json()
  if (!response.ok) throw new Error(data.detail || 'Serwer odrzucił żądanie.')
  return data
}

export default function QtLab() {
  const [lessonIndex, setLessonIndex] = useState(0)
  const [planOpen, setPlanOpen] = useState(false)
  const [taskOpen, setTaskOpen] = useState(false)
  const drafts = useRef(new Map())
  const lesson = lessons[lessonIndex]

  return <div className="lab">
    <header className="lab-header">
      <div className="lab-brand"><b aria-hidden="true">Qt</b> Widgets Lab</div>
      <span className="lab-platform">C++ / WebAssembly</span>
    </header>
    <LessonWorkspace key={lesson.id} lesson={lesson} lessonIndex={lessonIndex}
      selectLesson={setLessonIndex} drafts={drafts.current}
      planOpen={planOpen} togglePlan={() => setPlanOpen(open => !open)}
      taskOpen={taskOpen} toggleTask={() => setTaskOpen(open => !open)} />
  </div>
}

function LessonWorkspace({ lesson, lessonIndex, selectLesson, drafts, planOpen, togglePlan, taskOpen, toggleTask }) {
  const host = useRef(null)
  const editor = useRef(null)
  const running = useRef(false)
  const controller = useRef(null)
  const [phase, setPhase] = useState('idle')
  const [activeMode, setActiveMode] = useState(null)
  const [timing, setTiming] = useState('')
  const [diagnostic, setDiagnostic] = useState('')
  const [preview, setPreview] = useState(null)
  const [empty, setEmpty] = useState(() => !(drafts.get(lesson.id) ?? lesson.source).trim())
  const [revision, setRevision] = useState(1)
  const busy = phase === 'queued' || phase === 'building'

  useEffect(() => {
    document.title = `${lesson.title} · Qt Lab`
    const view = monaco.editor.create(host.current, {
      value: drafts.get(lesson.id) ?? lesson.source, language: 'cpp', theme: 'vs-dark', automaticLayout: true,
      ariaLabel: 'Kod C++ w pliku main.cpp', minimap: { enabled: false },
      fontSize: 13, lineHeight: 21, lineNumbersMinChars: 3, tabSize: 4,
      scrollBeyondLastLine: false, folding: false, padding: { top: 14 },
    })
    editor.current = view
    const model = view.getModel()
    const subscription = view.onDidChangeModelContent(() => {
      const source = model.getValue()
      drafts.set(lesson.id, source)
      setRevision(model.getVersionId())
      setEmpty(!source.trim())
      monaco.editor.setModelMarkers(model, 'compiler', [])
    })
    return () => {
      controller.current?.abort()
      subscription.dispose()
      view.dispose()
      model.dispose()
    }
  }, [drafts, lesson])

  async function run(mode) {
    if (running.current || !editor.current) return
    running.current = true
    controller.current = new AbortController()
    const { signal } = controller.current
    const model = editor.current.getModel()
    const version = model.getVersionId()
    const started = performance.now()
    setActiveMode(mode)
    setTiming('')
    setPhase('queued')
    setDiagnostic('')
    monaco.editor.setModelMarkers(model, 'compiler', [])
    try {
      const job = await request(mode === 'fast' ? '/api/builds/fast' : '/api/builds', {
        method: 'POST', headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ source: model.getValue() }), signal,
      })
      let result = job
      for (;;) {
        signal.throwIfAborted()
        if (result.state === 'failed') {
          const match = result.diagnostics.match(/main\.cpp:(\d+):(\d+): (?:fatal )?error: ([^\n]+)/)
          if (match && model.getVersionId() === version) {
            const [, line, column, message] = match
            monaco.editor.setModelMarkers(model, 'compiler', [{
              severity: monaco.MarkerSeverity.Error, message, startLineNumber: +line,
              endLineNumber: +line, startColumn: +column, endColumn: +column + 1,
            }])
            editor.current.revealLineInCenter(+line)
          }
          throw new Error(result.diagnostics)
        }
        setPhase(result.state)
        if (result.state === 'succeeded') {
          setTiming(`${((performance.now() - started) / 1000).toLocaleString('pl-PL', {maximumFractionDigits: 2})} s${job.cached ? ' · z pamięci podręcznej' : ''}`)
          setPreview(previous => ({ url: result.previewUrl, version, id: job.buildId, run: (previous?.run ?? 0) + 1 }))
          break
        }
        await new Promise(resolve => setTimeout(resolve, mode === 'fast' ? 150 : 600))
        result = await request('/api/builds/' + job.buildId, { signal })
      }
    } catch (error) {
      if (!signal.aborted) {
        setDiagnostic(error.message)
        setPhase('failed')
      }
    } finally {
      running.current = false
    }
  }

  return <>
    <div className="lab-toolbar">
      <div className="sidebar-actions">
        <button type="button" className="sidebar-toggle" aria-expanded={planOpen} aria-controls="lesson-plan" onClick={togglePlan}>
          Plan lekcji
        </button>
        <button type="button" className="sidebar-toggle" aria-expanded={taskOpen} aria-controls="lesson-task" onClick={toggleTask}>
          Zadanie
        </button>
      </div>
      <div className="lesson-heading">
        <span className="lesson-id">Lekcja {lessonIndex + 1} z {lessons.length}</span>
        <h1>{lesson.title}</h1>
      </div>
      <div className="build-actions">
        <button className="lab-run" onClick={() => run('docker')} disabled={busy || empty} title="Kompiluj w Dockerze">
          <span aria-hidden="true">▷</span> {busy && activeMode === 'docker' ? 'Budowanie…' : 'Uruchom'}</button>
        <button className="lab-run fast-run" onClick={() => run('fast')} disabled={busy || empty} title="Kompiluj lokalnie na Macu">
          {busy && activeMode === 'fast' ? 'Budowanie…' : 'Szybki build'}</button>
      </div>
    </div>
    <main className="lab-workspace">
      <aside className="lab-sidebar plan-sidebar" id="lesson-plan" aria-labelledby="plan-title" hidden={!planOpen}>
        <h2 id="plan-title">Plan lekcji</h2>
        <nav aria-labelledby="plan-title">
          <ol className="lesson-list">
            {lessons.map((item, index) => <li key={item.id}>
              <button type="button" aria-current={index === lessonIndex ? 'step' : undefined}
                autoFocus={planOpen && index === lessonIndex}
                onClick={() => selectLesson(index)}>{item.title}</button>
            </li>)}
          </ol>
        </nav>
      </aside>
      <aside className="lab-sidebar task-sidebar" id="lesson-task" aria-labelledby="task-title" hidden={!taskOpen}>
        <h2 id="task-title">Zadanie</h2>
        {lesson.task}
      </aside>
      <div className="lab-panes">
        <section className="lab-pane"><header><h2>Edytor</h2><span>main.cpp</span></header>
          <div className="editor-host" ref={host} /></section>
        <section className="lab-pane"><header><h2>Podgląd</h2>
          <span>{preview ? 'Build ' + preview.id.slice(0, 8) : 'Qt Widgets'}</span></header>
          <div className="preview-area">{preview
            ? <iframe key={preview.run} title="Skompilowana aplikacja Qt" sandbox="allow-scripts allow-same-origin" src={preview.url} />
            : <div className="preview-empty"><div className="window-icon" aria-hidden="true"><i /></div>
              <strong>{busy ? 'Trwa budowanie aplikacji' : 'Tu pojawi się aplikacja'}</strong>
              <span>{busy ? 'Podgląd otworzy się po kompilacji.' : 'Skompiluj main.cpp, aby otworzyć podgląd.'}</span></div>}</div>
          {preview && (revision !== preview.version || phase === 'failed') &&
            <div className="previous">Podgląd ostatniej udanej kompilacji.</div>}
        </section>
      </div>
    </main>
    <section className="build-log" aria-labelledby="build-result">
      <h2 id="build-result">Wynik kompilacji</h2>
      <span className={'phase ' + phase} role="status">{phases[phase]}{timing && ` · ${timing}`}</span>
      {diagnostic && <pre role="alert" tabIndex={0}>{diagnostic}</pre>}
    </section>
  </>
}
