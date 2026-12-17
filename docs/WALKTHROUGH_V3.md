# Investigación v0.3 — ruta y trazabilidad (17/12/2026)

Objetivo: juego completo de Steam, reimplementación C++20 para Old 3DS y pruebas PC. La ruta que sigue el prototipo se reconstruye de **capítulos publicados por dos autores independientes**, logros oficiales y texto de fuentes de gameplay. No se pudo obtener reproducción de los fotogramas de los vídeos de YouTube ni transcripciones completas de los longplays; por tanto, no es una auditoría audiovisual minuto a minuto ni una especificación completa del juego.

## Fuentes primarias y secundarias

- A: Alpha Beta Gamer, 07/03/2026, recorrido editado: https://www.youtube.com/watch?v=_ASgUqSPDlo . Su descripción advierte que recorta pacientes/operaciones y añade voz propia a la terminal; además deja sin reparar la calibración en las dos últimas rondas. No usar para contar pacientes ni recuperar audio original.
- B: BENG, 22/03/2026, recorrido anunciado como íntegro y sin comentarios: https://www.youtube.com/watch?v=50vlWaxwV3Q . Útil como primera referencia para capturar los puntos de control. Sólo se verificaron los capítulos publicados, no la ausencia real de cortes.
- C: The Pooh, 07/03/2026, recorrido anunciado completo sin comentarios: https://www.youtube.com/watch?v=rNpFCqK3Emo . Duración publicada 2:09:53. Sin capítulos detallados recuperados. No se usa como prueba de mecánicas específicas.
- D: descripción oficial https://store.steampowered.com/app/4173750/ y logros https://steamcommunity.com/achievements/4173750 . Confirmación de mecánicas y cinco hitos numerados, no de parámetros internos.
- E: reseña de Brandon Craw, 14/04/2026: https://www.startmenu.co.uk/home/review-angel-engine . Aporta flujo de interacción, tolerancia a anestesia, calor y cuentas de terminal; no proporciona configuración de niveles.
- F: transcripción automática del directo de LIRIK https://www.twitchtranscripts.com/channel/lirik/2717186613 (tramo 04:37–05:00). Contiene explicación del panel y averías; no constituye un longplay. Puede contener errores de reconocimiento.
- G: guía de demo, 13/02/2026: https://steamcommunity.com/app/4173750/discussions/0/819227976894829488/ . Confirma ajustes y acciones de mouse de esa versión, no de la versión final.
- H: guía de fans, 20/09/2026: https://www.angelengine.wiki/es/guides/angel-engine-walkthrough/ . Reconoce que el orden detallado, desbloqueos y final siguen sin validarse.
- I: discusiones https://steamcommunity.com/app/4173750/discussions/0/805723331253839550/ y https://steamcommunity.com/app/4173750/discussions/0/832745563399311533/ . Informes comunitarios sobre fase final y amenaza; no verificados.

## Cronología de checkpoints

Las marcas son posiciones de vídeo y **no** duración de operaciones del juego. A y B no necesariamente corresponden al mismo parche o dificultad. A separa los intervalos narrativos; B los incluye en el capítulo precedente o siguiente, sin desglose.

| Hito | A | B | Cambio de mecánica según A | Confianza |
|---|---:|---:|---|---|
| Introducción | 00:00 | 00:00 | Orientación inicial | Alta para orden |
| Operación 1 | 05:21 | 03:54 | Bucle de tratamiento | Alta para orden |
| Intervalo 1 | 08:08 | — | Acceso/narrativa por terminal | Media, contenido desconocido |
| Operación 2 | 16:11 | 09:22 | Fusibles | Media-alta |
| Intervalo 2 | 19:03 | — | Narrativa | Alta para existencia del capítulo |
| Operación 3 | 24:54 | 22:17 | Agua bendita y calibración | Media-alta |
| Intervalo 3 | 28:09 | — | Narrativa | Alta para existencia del capítulo |
| Operación 4 | 34:48 | 42:16 | Cortes eléctricos | Media-alta |
| Intervalo 4 | 37:50 | — | Narrativa | Alta para existencia del capítulo |
| Operación 5 | 42:17 | 1:06:53 | Complejidad creciente | Media |
| Intervalo 5 | 45:15 | — | Narrativa | Alta para existencia del capítulo |
| REDACTED | 48:13 | 1:29:15 | Fase avanzada con fallos/muertes | Alta para nombre/orden; reglas desconocidas |
| Final | 55:47 | 1:37:12 | Cierre de la ruta mostrada | Alta para checkpoint; no para contenido |

## Modelo funcional y límites

La reseña E describe una sala fija, selección de lesiones con un cursor asociado al brazo, elección de técnica, minijuegos, sedación que disminuye y dosis progresivamente menos eficaces. También menciona disipación con un minijuego entre pacientes y códigos para acceder a otras cuentas. Los logros D identifican jeringa, láser, laberinto, sutura, fallos de controles, escape, falta de oxígeno y restauración eléctrica. E menciona cinco técnicas y memoria direccional, pero no identifica inequívocamente la quinta ni sus reglas. La transcripción F (04:38–04:40) corrobora panel y sedación, y (04:58:26–04:59:14) describe fusibles de sistemas individuales, incluido oxígeno; el jugador menciona una muerte por asfixia justo antes. El diagnóstico implementa sólo una avería de oxígeno, no el mapa completo de fusibles.

La ruta propuesta es INTRO → TERMINAL → CIRUGÍA ↔ PUZLE → ENFRIAMIENTO → siguiente paciente o TERMINAL de la siguiente operación. Desde fases activas puede llegarse a FALLO → reintento. Tras REDACTED se muestra un checkpoint END, no el desenlace original. No se confirma que existan sólo seis operaciones en todas las variantes, ni que todas las bifurcaciones estén aquí. Una entrada comunitaria adicional `7285934` (fuente I), la mención del técnico `58351` en F y el código papal de los logros requieren comprobación; no son las claves de la simulación. No se copian diálogos, grabaciones ni modelos.

## Parámetros que NO son conocimiento del juego

`Fixture` y los comentarios en `include/campaign.hpp` marcan los valores de diagnóstico: 12 pacientes y 74 posiciones en seis operaciones, tiempos de sedación/avería, tolerancia, código de un dígito 1–6, cuadrícula 3×3, soluciones y secuencias de puzles, disparadores únicos de fallos y reintento. El uso del agua bendita y la calibración son acciones simplificadas; la disipación es una reducción de calor manual, no el minijuego del original. No hay contraseñas originales integradas. La geometría es original de prueba, sin texturas, animaciones, cinemáticas ni audio del juego. Las decisiones no aprobadas se aíslan en este modo explícitamente experimental; no son cambios al objetivo de fidelidad.

## Qué documentar al ver los longplays (para una siguiente versión fiel)

Usar `docs/OBSERVATIONS_TEMPLATE.csv`: para cada checkpoint registrar URL, inicio y fin, parche/dificultad si se ve, cuenta y orden de pacientes, estado antes/después, acción observable, icono/herramienta, medición de barra, regla candidata y nivel de confianza. Separar vídeo observado de inferencias, y repetir cada fallo con y sin la intervención. No usar fotogramas del longplay como recursos distribuibles. Validar visualmente el final, el camino alternativo y los créditos antes de codificarlos. Contar todos los pacientes en B o C, no en A. El archivo debe contener una fila por evento, no una fila por capítulo.
