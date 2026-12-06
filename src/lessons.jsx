import React from 'react'
import counter from '../compiler/main.cpp?raw'
import slider from '../compiler/lessons/slider.cpp?raw'
import radioSource from '../compiler/lessons/radio-button/main.cpp?raw'
import radioDescription from '../compiler/lessons/radio-button/opis.md?raw'
import checkBoxSource from '../compiler/lessons/check-box/main.cpp?raw'
import checkBoxDescription from '../compiler/lessons/check-box/opis.md?raw'
import comboBoxSource from '../compiler/lessons/combo-box/main.cpp?raw'
import comboBoxDescription from '../compiler/lessons/combo-box/opis.md?raw'
import lineEditSource from '../compiler/lessons/line-edit/main.cpp?raw'
import lineEditDescription from '../compiler/lessons/line-edit/opis.md?raw'
import deliveryMethodSource from '../compiler/lessons/delivery-method/main.cpp?raw'
import deliveryMethodDescription from '../compiler/lessons/delivery-method/opis.md?raw'
import deliveryAddonsSource from '../compiler/lessons/delivery-addons/main.cpp?raw'
import deliveryAddonsDescription from '../compiler/lessons/delivery-addons/opis.md?raw'
import ticketFilterSource from '../compiler/lessons/ticket-filter/main.cpp?raw'
import ticketFilterDescription from '../compiler/lessons/ticket-filter/opis.md?raw'
import customerEditorSource from '../compiler/lessons/customer-editor/main.cpp?raw'
import customerEditorDescription from '../compiler/lessons/customer-editor/opis.md?raw'

function inlineMarkdown(text) {
  return text.split(/(`[^`]+`|\*\*[^*]+\*\*)/).map((part, index) => {
    if (part.startsWith('`') && part.endsWith('`')) return <code key={index}>{part.slice(1, -1)}</code>
    if (part.startsWith('**') && part.endsWith('**')) return <strong key={index}>{part.slice(2, -2)}</strong>
    return part
  })
}

function lessonFromMarkdown(id, source, description) {
  const [heading, ...body] = description.trim().split('\n')
  const task = body.join('\n').trim().split(/^```cpp\n([\s\S]*?)^```$/m).map((part, index) => {
    if (index % 2 === 1) {
      return <pre key={index}><code>{part.trimEnd()}</code></pre>
    }

    const blocks = part.trim().replace(/^(## .+)\n/gm, '$1\n\n').split(/\n\s*\n/)
    return blocks.filter(Boolean).map((block, blockIndex) => {
      const key = `${index}-${blockIndex}`
      if (block.startsWith('## ')) return <h3 key={key}>{block.slice(3)}</h3>

      const lines = block.split('\n')
      const marker = /^(?:\d+\. |[-] )/
      if (lines.every(line => marker.test(line))) {
        const List = block.startsWith('- ') ? 'ul' : 'ol'
        return <List key={key}>{lines.map((line, lineIndex) =>
          <li key={lineIndex}>{inlineMarkdown(line.replace(marker, ''))}</li>
        )}</List>
      }

      return <p key={key}>{inlineMarkdown(block)}</p>
    })
  })

  return { id, title: heading.slice(2), source, task }
}

export const lessons = [
  {
    id: 'counter',
    title: 'Licznik kliknięć',
    source: counter,
    task: <>
      <p>Zmień <code>count += 1</code> na <code>count += 2</code> w pliku <code>main.cpp</code>.</p>
      <p>Skompiluj program i kliknij trzy razy „Dodaj” w podglądzie. Licznik powinien pokazać kolejno 2, 4 i 6.</p>
    </>,
  },
  {
    id: 'slider',
    title: 'Suwak i sygnały Qt',
    source: slider,
    task: <>
      <p>Ustaw zakres suwaka od 0 do 100 i wartość początkową 25. Uzupełnij lambdę połączoną z <code>valueChanged</code>, aby zmieniała tekst etykiety, np. na „25%”.</p>
      <p>Skompiluj program. W podglądzie sprawdź wartość początkową i przesuń suwak do obu krańców. Etykieta powinna pokazać 0% i 100%.</p>
    </>,
  },
  lessonFromMarkdown('radio-button', radioSource, radioDescription),
  lessonFromMarkdown('check-box', checkBoxSource, checkBoxDescription),
  lessonFromMarkdown('combo-box', comboBoxSource, comboBoxDescription),
  lessonFromMarkdown('line-edit', lineEditSource, lineEditDescription),
  lessonFromMarkdown('delivery-method', deliveryMethodSource, deliveryMethodDescription),
  lessonFromMarkdown('delivery-addons', deliveryAddonsSource, deliveryAddonsDescription),
  lessonFromMarkdown('ticket-filter', ticketFilterSource, ticketFilterDescription),
  lessonFromMarkdown('customer-editor', customerEditorSource, customerEditorDescription),
]
