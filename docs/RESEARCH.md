# Investigación inicial — 16 diciembre 2026

## Identificación y alcance

El candidato principal es **Angel Engine**, AppID Steam 4173750, publicado el 6-03-2026 por Aurakenn Games, de HMS Studios y Black Lantern Collective. La demo oficial tiene AppID 4374740. SteamDB detecta Unity, Burst e IL2CPP; no es el framework C++ homónimo ni el juego de rol en PDF de G. Cardús. No se encontró una build archivada legítima y verificada en las búsquedas de Internet Archive/itch.io, ni un repositorio público del código del juego. No se descargó ninguna build ni se inspeccionó un paquete real. La serie web original y el juego son obras distintas en el mismo universo; no deben mezclarse sus escenas por defecto.

## Reconstrucción parcial, no árbol exhaustivo

La descripción oficial documenta cirugía bajo presión, brazo mecánico, gestión de equipos y amenazas. La descripción con capítulos del vídeo de Alpha Beta Gamer del 7-03-2026 ofrece este recorrido abreviado. No se ha inspeccionado el vídeo fotograma a fotograma. El autor indica que recortó operaciones y añadió voz propia en terminal; no usar esa voz como recurso original ni deducir tiempos internos de juego del montaje.

| Nodo observado en capítulos del vídeo | Evidencia temporal | Mecánica nueva señalada |
|---|---|---|
| Introducción | 00:00 | exposición inicial |
| Operación 1 | 05:21 | cirugía inicial |
| Intervalo narrativo 2 | 08:08 | terminal / historia |
| Operación 2 | 16:11 | caja de fusibles |
| Intervalo narrativo 3 | 19:03 | historia |
| Operación 3 | 24:54 | agua bendita y calibración |
| Intervalo narrativo 4 | 28:09 | historia |
| Operación 4 | 34:48 | corte eléctrico |
| Intervalo narrativo 5 | 37:50 | historia |
| Operación 5 | 42:17 | aumento de dificultad |
| Intervalo narrativo 6 | 45:15 | historia |
| Operación redactada | 48:13 | dos muertes mostradas según autor |
| Final | 55:47 | conclusión del recorrido mostrado |

Los logros de Steam aportan evidencia de minijuegos de jeringa, láser, laberinto, costura, fallos y muertes. No establecen reglas, contraseñas, número exhaustivo de finales, probabilidades ni condiciones exactas. El recorrido lineal anterior no prueba ausencia de bifurcaciones.

Modelo conceptual pendiente de validar: introducción -> intervalo narrativo -> operación -> siguiente intervalo si se supera; durante operación, posibles fallos de equipos/amenazas; muerte o fallo según condición. No confundir propuesta de modelado con reconstrucción verificada.

## Procedimiento de ingeniería inversa pendiente

1. Fijar build (demo o completa), plataforma, versión, hash y origen autorizado.
2. Inventariar assets y escena/objetos, localizar texto y recursos de referencia; examinar las secuencias de UI y los minijuegos por observación o mediante información exportable de Unity. IL2CPP no equivale a disponer de código fuente C#.
3. Registrar por escena los estados, transición, condición, duración, entradas, recurso y evidencia (build + ubicación/tiempo). Repetir trayectorias con distintas respuestas. No completar huecos inventando eventos.
4. Comparar fidelidad visual y jugable con el original, decidir cuáles mecanismos 3D se conservan y cuáles se adaptan a la pantalla táctil. Exportar únicamente datos autorizados para la finalidad prevista.

## Fuentes consultadas

- https://store.steampowered.com/app/4173750/ — descripción y publicación.
- https://store.steampowered.com/app/4374740/ — demo oficial.
- https://steamdb.info/app/4173750/depots/ — tecnología detectada, IL2CPP y Burst.
- https://www.youtube.com/watch?v=_ASgUqSPDlo — capítulos y descripción de recorrido abreviado.
- https://www.youtube.com/watch?v=50vlWaxwV3Q — segundo recorrido localizado, no analizado fotograma a fotograma.
- https://steamcommunity.com/achievements/4173750 — evidencia de minijuegos y fallos.
- https://www.angelengine.wiki/ — guía independiente, contrastar versión y fuentes.
- https://github.com/massivedanger/angel-engine — framework C++ distinto.
- https://cardus.itch.io/angel-engine — juego de rol de mesa homónimo, no build de Unity.
- https://github.com/K0lb3/UnityPy y https://github.com/AssetRipper/AssetRipper — herramientas de extracción.

## Actualización 0.2: alcance confirmado y evidencia adicional

Se confirma el objetivo de reimplementar la versión comercial completa, no la demo ni una experiencia inspirada en la serie. La geometría y los controles sintéticos de la sonda 3D no se presentan como evidencia del original. Se revisó nuevamente la ficha de Steam y los logros oficiales: corroboran el brazo, la presión temporal, los tipos de minijuegos, fusibles, energía, sobrecalentamiento, contraseñas y condiciones de fallo. La guía independiente confirma que las fuentes públicas consultadas no establecen reglas completas. La matriz `EVIDENCE.csv` separa las mecánicas cuya existencia está documentada de los datos todavía necesarios. No se ha obtenido una copia del juego ni observado fotograma por fotograma cada ruta. No se ha reconstruido todavía un árbol exhaustivo.

- https://www.angelengine.wiki/es/guides/angel-engine-surgery-minigames/
- https://www.angelengine.wiki/guides/angel-engine-beginners-guide/
- https://github.com/devkitPro/3ds-examples/tree/master/graphics/gpu/simple_tri — referencia API PICA200.
- https://github.com/devkitPro/3ds-examples/tree/master/graphics/gpu/textured_cube — referencia API de perspectiva y VBO.
- https://github.com/devkitPro/docker — imagen de compilación propuesta para CI.
- https://azahar-emu.org/pages/download/ — emulador PC.
