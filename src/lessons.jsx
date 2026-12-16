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
import v1PushButtonSource from '../compiler/lessons/v1-push-button/starter.cpp?raw'
import v1PushButtonDescription from '../compiler/lessons/v1-push-button/opis.md?raw'
import v1LabelSource from '../compiler/lessons/v1-label/starter.cpp?raw'
import v1LabelDescription from '../compiler/lessons/v1-label/opis.md?raw'
import v1LineEditSource from '../compiler/lessons/v1-line-edit/starter.cpp?raw'
import v1LineEditDescription from '../compiler/lessons/v1-line-edit/opis.md?raw'
import v1ComboBoxSource from '../compiler/lessons/v1-combo-box/starter.cpp?raw'
import v1ComboBoxDescription from '../compiler/lessons/v1-combo-box/opis.md?raw'
import v1CheckBoxSource from '../compiler/lessons/v1-check-box/starter.cpp?raw'
import v1CheckBoxDescription from '../compiler/lessons/v1-check-box/opis.md?raw'
import v1MessageBoxSource from '../compiler/lessons/v1-message-box/starter.cpp?raw'
import v1MessageBoxDescription from '../compiler/lessons/v1-message-box/opis.md?raw'
import v1TextEditSource from '../compiler/lessons/v1-text-edit/starter.cpp?raw'
import v1TextEditDescription from '../compiler/lessons/v1-text-edit/opis.md?raw'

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

    const blocks = part.trim().replace(/^(#{2,3} .+)\n/gm, '$1\n\n').split(/\n\s*\n/)
    return blocks.filter(Boolean).map((block, blockIndex) => {
      const key = `${index}-${blockIndex}`
      if (block.startsWith('## ')) return <h3 key={key}>{block.slice(3)}</h3>
      if (block.startsWith('### ')) return <h4 key={key}>{block.slice(4)}</h4>

      const lines = block.split('\n')
      if (lines.every(line => /^\|.*\|$/.test(line)) && /^\|(?:\s*-+\s*\|)+$/.test(lines[1])) {
        const [headers, , ...rows] = lines.map(line => line.slice(1, -1).split('|'))
        return <table key={key}>
          <thead><tr>{headers.map((cell, cellIndex) =>
            <th key={cellIndex} scope="col">{inlineMarkdown(cell.trim())}</th>
          )}</tr></thead>
          <tbody>{rows.map((row, rowIndex) => <tr key={rowIndex}>
            {row.map((cell, cellIndex) => <td key={cellIndex}>{inlineMarkdown(cell.trim())}</td>)}
          </tr>)}</tbody>
        </table>
      }

      const marker = /^(?:\d+\. |[-] )/
      if (lines.every(line => marker.test(line))) {
        const List = block.startsWith('- ') ? 'ul' : 'ol'
        return <List key={key}>{lines.map((line, lineIndex) =>
          <li key={lineIndex}>{inlineMarkdown(line.replace(marker, ''))}</li>
        )}</List>
      }

      return <p key={key}>{block.split(/ {2,}\n/).map((line, lineIndex) =>
        <React.Fragment key={lineIndex}>
          {lineIndex > 0 && <br />}
          {inlineMarkdown(line)}
        </React.Fragment>
      )}</p>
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
  lessonFromMarkdown('v1-push-button', v1PushButtonSource, v1PushButtonDescription),
  lessonFromMarkdown('v1-label', v1LabelSource, v1LabelDescription),
  lessonFromMarkdown('v1-line-edit', v1LineEditSource, v1LineEditDescription),
  lessonFromMarkdown('v1-combo-box', v1ComboBoxSource, v1ComboBoxDescription),
  lessonFromMarkdown('v1-check-box', v1CheckBoxSource, v1CheckBoxDescription),
  lessonFromMarkdown('v1-message-box', v1MessageBoxSource, v1MessageBoxDescription),
  lessonFromMarkdown('v1-text-edit', v1TextEditSource, v1TextEditDescription),
]
