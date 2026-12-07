import React, { useEffect, useRef, useState, useSyncExternalStore } from 'react'
import { Button } from '@ui-sdk/react/button'
import { Resizable, ResizableHandle, ResizablePanel } from '@ui-sdk/react/resizable'
import { Braces, CodeXml, ListTodo, ListTree, Monitor, Play, RotateCcw, Save, Zap } from 'lucide-react'
import * as monaco from 'monaco-editor/esm/vs/editor/editor.api'
import 'monaco-editor/esm/vs/basic-languages/cpp/cpp.contribution'
import EditorWorker from 'monaco-editor/esm/vs/editor/editor.worker?worker'
import { lessons } from './lessons.jsx'
import './qt.css'

self.MonacoEnvironment = { getWorker: () => new EditorWorker() }

monaco.editor.defineTheme('qt-lab-dark', {
  base: 'vs-dark', inherit: true, rules: [],
  colors: {
    'editor.background': '#141414',
    'editor.lineHighlightBackground': '#222222',
    'editorLineNumber.foreground': '#8c8c8c',
    'editorLineNumber.activeForeground': '#dedede',
    'editorCursor.foreground': '#9ac2ff',
  },
})

const phases = {
  idle: 'Gotowy do kompilacji', queued: 'W kolejce', building: 'Kompilowanie…',
  succeeded: 'Skompilowano', failed: 'Błąd',
}

const stackedLayout = window.matchMedia('(max-width: 760px)')
const isStacked = () => stackedLayout.matches
function subscribeToLayout(callback) {
  stackedLayout.addEventListener('change', callback)
  return () => stackedLayout.removeEventListener('change', callback)
}

async function request(path, options) {
  const response = await fetch(path, options)
  if (!response.headers.get('content-type')?.includes('application/json')) {
    throw new Error('API jest niedostępne. Sprawdź, czy serwer działa.')
  }
  const data = await response.json()
  if (!response.ok) throw new Error(data.detail || 'Serwer odrzucił żądanie.')
  return data
}

export default function QtLab() {
  const [lessonIndex, setLessonIndex] = useState(0)
  const [sidebar, setSidebar] = useState('task')
  const drafts = useRef(new Map())
  const lesson = lessons[lessonIndex]

  return <div className="lab">
    <header className="lab-header">
      <div className="lab-brand"><b aria-hidden="true">Qt</b> Qt Widgets Lab</div>
      <span className="lab-platform">C++ / WebAssembly</span>
    </header>
    <LessonWorkspace key={lesson.id} lesson={lesson} lessonIndex={lessonIndex}
      selectLesson={setLessonIndex} drafts={drafts.current}
      sidebar={sidebar} toggleSidebar={panel => setSidebar(active => active === panel ? null : panel)} />
  </div>
}

function LessonWorkspace({ lesson, lessonIndex, selectLesson, drafts, sidebar, toggleSidebar }) {
  const host = useRef(null)
  const activeLessonButton = useRef(null)
  const editor = useRef(null)
  const running = useRef(false)
  const controller = useRef(null)
  const [phase, setPhase] = useState('idle')
  const [activeMode, setActiveMode] = useState(null)
  const [timing, setTiming] = useState('')
  const [diagnostic, setDiagnostic] = useState('')
  const [preview, setPreview] = useState(null)
  const [source, setSource] = useState(() => drafts.get(lesson.id) ?? lesson.source)
  const [savedSource, setSavedSource] = useState(null)
  const [saveAction, setSaveAction] = useState('loading')
  const [saveError, setSaveError] = useState('')
  const [saveMessage, setSaveMessage] = useState('')
  const [revision, setRevision] = useState(1)
  const busy = phase === 'queued' || phase === 'building'
  const empty = !source.trim()
  const savePath = `/api/lessons/${lesson.id}/save`
  const dirty = source !== (savedSource ?? lesson.source)
  const saving = saveAction === 'save' || saveAction === 'reset'
  const stacked = useSyncExternalStore(subscribeToLayout, isStacked, () => false)
  const orientation = stacked ? 'vertical' : 'horizontal'

  useEffect(() => {
    document.title = `${lesson.title} · Qt Lab`
    activeLessonButton.current?.focus()
    const view = monaco.editor.create(host.current, {
      value: drafts.get(lesson.id) ?? lesson.source, language: 'cpp', theme: 'qt-lab-dark', automaticLayout: true,
      readOnly: true,
      ariaLabel: 'Kod C++ w pliku main.cpp', minimap: { enabled: false },
      fontSize: 13, lineHeight: 21, lineNumbersMinChars: 3, tabSize: 4,
      scrollBeyondLastLine: false, folding: false, padding: { top: 14 },
    })
    editor.current = view
    const model = view.getModel()
    const load = new AbortController()
    const subscription = view.onDidChangeModelContent(() => {
      const current = model.getValue()
      drafts.set(lesson.id, current)
      setSource(current)
      setRevision(model.getVersionId())
      monaco.editor.setModelMarkers(model, 'compiler', [])
    })
    request(savePath, { signal: load.signal, cache: 'no-store' }).then(({ source: saved }) => {
      if (load.signal.aborted) return
      setSavedSource(saved)
      if (!drafts.has(lesson.id) && saved !== null) {
        model.setValue(saved)
        drafts.delete(lesson.id)
      }
    }).catch(() => {
      if (!load.signal.aborted) setSaveError('Nie udało się odczytać zapisu lekcji.')
    }).finally(() => {
      if (load.signal.aborted) return
      view.updateOptions({ readOnly: false })
      setSaveAction(null)
    })
    return () => {
      load.abort()
      controller.current?.abort()
      subscription.dispose()
      view.dispose()
      model.dispose()
    }
  }, [drafts, lesson, savePath])

  async function changeSave(action) {
    if (saveAction || !editor.current) return
    const reset = action === 'reset'
    if (reset && !window.confirm('Przywrócić kod startowy i usunąć zapis tej lekcji?')) return
    const view = editor.current
    const model = view.getModel()
    setSaveAction(action)
    setSaveMessage('')
    setSaveError('')
    try {
      if (reset) {
        view.updateOptions({ readOnly: true })
        await request(savePath, { method: 'DELETE' })
        model.setValue(lesson.source)
        drafts.delete(lesson.id)
        setSavedSource(null)
        setPreview(null)
        setPhase('idle')
        setDiagnostic('')
        setTiming('')
        setSaveMessage('Przywrócono kod startowy.')
      } else {
        const { source: saved } = await request(savePath, {
          method: 'PUT', headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ source: model.getValue() }),
        })
        setSavedSource(saved)
        if (model.getValue() === saved) drafts.delete(lesson.id)
        setSaveMessage('Zapisano kod lekcji.')
      }
    } catch (error) {
      setSaveError(error.message)
    } finally {
      if (reset) view.updateOptions({ readOnly: false })
      setSaveAction(null)
    }
  }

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
    <div className="lab-toolbar" role="group" aria-label="Narzędzia lekcji">
      <div className="sidebar-actions">
        <Button className="sidebar-toggle" aria-label="Zadanie" title="Zadanie"
          aria-expanded={sidebar === 'task'} aria-controls={sidebar ? 'lesson-materials' : undefined}
          onClick={() => toggleSidebar('task')}>
          <ListTodo size={16} aria-hidden="true" />
        </Button>
        <Button className="sidebar-toggle" aria-label="Plan lekcji" title="Plan lekcji"
          aria-expanded={sidebar === 'plan'} aria-controls={sidebar ? 'lesson-materials' : undefined}
          onClick={() => toggleSidebar('plan')}>
          <ListTree size={16} aria-hidden="true" />
        </Button>
      </div>
      <div className="lesson-heading" title={`Lekcja ${lessonIndex + 1} z ${lessons.length} · ${lesson.title}`}>
        <span className="lesson-id">Lekcja {lessonIndex + 1} z {lessons.length}</span>
        <span className="lesson-divider" aria-hidden="true">/</span>
        <h1>{lesson.title}</h1>
      </div>
      <div className="build-actions">
        <Button className="lab-run" onClick={() => run('docker')} disabled={busy || empty || saveAction === 'loading' || saveAction === 'reset'}
          aria-label="Uruchom w Dockerze" title="Uruchom w Dockerze">
          <Play size={14} aria-hidden="true" />
          <span>{busy && activeMode === 'docker' ? 'Budowanie…' : 'Uruchom'}</span>
        </Button>
        <Button className="lab-run fast-run" onClick={() => run('fast')} disabled={busy || empty || saveAction === 'loading' || saveAction === 'reset'}
          aria-label="Szybki build" title="Szybki build lokalnie na Macu">
          <Zap size={14} aria-hidden="true" />
          <span>{busy && activeMode === 'fast' ? 'Budowanie…' : 'Szybki build'}</span>
        </Button>
      </div>
    </div>
    <main className="lab-workspace">
      <Resizable className="lab-split" orientation={orientation}>
        {sidebar && <React.Fragment key="sidebar">
          <ResizablePanel id="lesson-materials" className={`lab-sidebar ${sidebar}-sidebar`}
            render={<aside aria-label={sidebar === 'task' ? 'Zadanie' : 'Plan lekcji'} />}
            defaultSize={stacked ? 28 : '330px'} minSize={stacked ? '100px' : '200px'} maxSize={55}>
            {sidebar === 'task' ? <>
              <h2 className="sidebar-heading"><ListTodo size={15} aria-hidden="true" /> Zadanie</h2>
              {lesson.task}
            </> : <nav aria-labelledby="plan-heading">
              <h2 className="sidebar-heading" id="plan-heading"><ListTree size={15} aria-hidden="true" /> Plan lekcji</h2>
              <ol className="lesson-list">
                {lessons.map((item, index) => <li key={item.id}>
                  <button type="button" aria-current={index === lessonIndex ? 'step' : undefined} disabled={saving}
                    ref={index === lessonIndex ? activeLessonButton : undefined}
                    onClick={() => selectLesson(index)}>
                    <span className="lesson-number" aria-hidden="true">{String(index + 1).padStart(2, '0')}</span>
                    {item.title}
                  </button>
                </li>)}
              </ol>
            </nav>}
          </ResizablePanel>
          <ResizableHandle className="pane-divider" aria-label="Zmień rozmiar panelu lekcji" />
        </React.Fragment>}
        <ResizablePanel key="workbench" id="lesson-workbench" className="lab-workbench"
          minSize={stacked ? '360px' : '420px'}>
          <Resizable className="lab-split" orientation={orientation}>
            <ResizablePanel id="lesson-editor" className="lab-pane" render={<section aria-labelledby="editor-title" />}
              defaultSize={53} minSize={stacked ? '160px' : '210px'}>
              <header><h2 id="editor-title">Edytor</h2><span className="editor-filename">main.cpp</span>
                <div className="editor-actions">
                  <Button className="editor-action" aria-label="Zapisz kod" title="Zapisz kod" disabled={!!saveAction}
                    onClick={() => changeSave('save')}><Save size={14} aria-hidden="true" /><span>Zapisz</span></Button>
                  <Button className="editor-action" aria-label="Wyzeruj ćwiczenie" title="Wyzeruj ćwiczenie"
                    disabled={!!saveAction || busy || (!dirty && savedSource === null && !saveError)}
                    onClick={() => changeSave('reset')}><RotateCcw size={14} aria-hidden="true" /><span>Wyzeruj</span></Button>
                </div>
              </header>
              <div className="editor-host" ref={host} />
              {saveError ? <div className="save-notice save-error" role="alert">{saveError}</div>
                : <div className="save-notice" role="status">{saveAction === 'loading' ? 'Odczytywanie zapisu…'
                  : saveAction === 'save' ? 'Zapisywanie…' : saveAction === 'reset' ? 'Przywracanie kodu…'
                    : dirty ? 'Niezapisane zmiany' : saveMessage}</div>}
            </ResizablePanel>
            <ResizableHandle className="pane-divider" aria-label="Zmień proporcje edytora i podglądu" />
            <ResizablePanel id="lesson-preview" className="lab-pane" render={<section aria-labelledby="preview-title" />}
              minSize={stacked ? '180px' : '200px'}>
              <header><h2 id="preview-title">Podgląd</h2>
                <span>{preview ? 'Build ' + preview.id.slice(0, 8) : 'Qt Widgets'}</span></header>
              <div className="preview-area">{preview
                ? <iframe key={preview.run} title="Skompilowana aplikacja Qt" sandbox="allow-scripts allow-same-origin" src={preview.url} />
                : <PreviewTree phase={phase} busy={busy} />}</div>
              {preview && (revision !== preview.version || phase === 'failed') &&
                <div className="previous">Podgląd ostatniej udanej kompilacji.</div>}
            </ResizablePanel>
          </Resizable>
        </ResizablePanel>
      </Resizable>
    </main>
    <section className="build-log" aria-labelledby="build-result">
      <h2 id="build-result">Wynik kompilacji</h2>
      <span className={'phase ' + phase} role="status">{phases[phase]}{timing && ` · ${timing}`}</span>
      {diagnostic && <pre role="alert" tabIndex={0}>{diagnostic}</pre>}
    </section>
  </>
}

function PreviewTree({ phase, busy }) {
  return <div className="preview-empty">
    <ul className="preview-tree" aria-label="Etapy podglądu" data-phase={phase}>
      <li className="tree-source"><CodeXml size={15} aria-hidden="true" /> main.cpp</li>
      <li className="tree-branch"><Braces size={15} aria-hidden="true" /> WebAssembly</li>
      <li className="tree-branch tree-output"><Monitor size={15} aria-hidden="true" /> Okno Qt Widgets</li>
    </ul>
    <p>{busy ? 'Kompilowanie aplikacji…' : phase === 'failed' ? 'Sprawdź wynik kompilacji.' : 'Uruchom kompilację, aby otworzyć okno Qt.'}</p>
  </div>
}
