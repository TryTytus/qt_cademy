import React from 'react'
import counter from '../compiler/main.cpp?raw'
import slider from '../compiler/lessons/slider.cpp?raw'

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
]
