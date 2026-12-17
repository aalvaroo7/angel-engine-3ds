# Arquitectura — alcance provisional

## Diseño técnico

La entrega prueba componentes compartidos por un posible demake 2D o un port jugable más fiel. No fija la dirección artística ni el contenido final. El lector portable usa archivo binario, offsets comprobados, fread de un fotograma y fseek solo al saltar. No carga clips completos. La textura ETC1 de 512x256 se reserva en memoria lineal y se actualiza después de esperar al GPU; PICA200 realiza el muestreo de bloques. La salida física superior es 400x240 y la inferior 320x240. El vídeo se remuestrea offline y se presenta a 15 o 20 FPS; la interfaz se actualiza por separado. El reproductor descarta cuadros atrasados. El audio mono Vorbis se decodifica de forma incremental hacia tres buffers PCM lineales. No hay `new`/`malloc` explícito en el bucle propio; stdio, Tremor y el SDK pueden usar memoria interna. No hay garantía de cero asignaciones dentro de dependencias.

## Presupuesto calculado (no medido)

| Elemento | Cálculo |
|---|---:|
| Textura ETC1 512x256 | 64 KiB |
| Staging CPU | 64 KiB |
| PCM 3 x 2048 muestras x 2 bytes | 12 KiB |
| Flujo SD 15 fps | 960 KiB/s |
| Flujo SD 20 fps | 1280 KiB/s |
| Vídeo 15 fps | 56.25 MiB/min |
| Vídeo 20 fps | 75 MiB/min |

No incluye estructuras de biblioteca, render targets, VRAM de fuentes, buffers de sistema, caché SD, decoder, stacks ni ejecutable. Medir estas partidas en el hardware antes de comprometer objetivo. ETC1 evita descomprimir vídeo completo en CPU pero consume más SD que vídeo temporal comprimido. El formato admite clips menores de 2 GiB para respetar fseek de 32 bits. Se usa 15 fps como valor de prueba reversible, no como decisión final. No se reserva VRAM para los clips, aunque el GPU lee la textura desde linear RAM.

## Formato AEV1 (24 bytes de cabecera)

`magic[4] = AEV1`, `u32 width=512`, `u32 height=256`, `u32 fps=15|20`, `u32 frame_count`, `u32 frame_bytes=65536`; enteros little endian. Datos: fotogramas ETC1 con layout GPU producido por `tex3ds -r`, sin mipmaps ni compresión adicional. No se presupone que ETC1 genérico de otra herramienta tenga la misma disposición. Audio separado de referencia. El sincronismo A/V es aproximado en el prototipo: no usa reloj de muestras como maestro, ni gestiona seek de audio, ni la suspensión APT de forma completa. No se presenta como reproductor final.

## Memoria: corrección al pliego

El mapa de memoria de 3dbrew documenta tipo de aplicación 2 = 96 MiB. No equivale a disponer de 96 MiB para dos heaps: libctru resta memoria ya comprometida del límite de proceso antes de asignar. Forzar 48+48 MiB puede abortar al inicio. Se dejan valores automáticos, que permiten probar también el modo estándar. Debe decidirse posteriormente si son necesarios 96 MiB y comprobar el valor en el exheader y en hardware. MVD queda fuera del objetivo Old 3DS.

## Criterios de validación pendientes

- ARM: compilar y enlazar con devkitARM real, verificar imports Tremor y SDK y empaquetado.
- Old 3DS: medir tiempo máximo/percentil 95 de fread, actualización de textura y render; 66.7 ms por fotograma a 15 fps, 50 ms a 20 fps, audio sin underruns; comprobar colores, orientación y formato ETC1.
- Medir memoria libre antes/después, VRAM libre, buffers y pérdidas de cuadro; probar SD de distinta velocidad, archivos corruptos y reinicio.
- Validar pausa/suspensión de APT, reloj maestro de audio, tiempo de carga y estabilidad prolongada.
- Definir implementación final de terminal, diales, registro de archivos, mecánicas de cirugía, cámara y rutas narrativas tras aprobar el alcance. No implementadas en 0.1.

## Referencias técnicas

https://www.3dbrew.org/wiki/Memory_layout
https://www.3dbrew.org/wiki/NCCH/Extended_Header
https://github.com/devkitPro/libctru/blob/master/libctru/source/system/allocateHeaps.c
https://github.com/devkitPro/3ds-examples
https://github.com/devkitPro/tex3ds
https://github.com/devkitPro/citro3d/blob/master/source/texture.c
https://github.com/devkitPro/citro3d/blob/master/source/renderqueue.c
https://github.com/devkitPro/citro2d
https://github.com/devkitPro/pacman-packages/blob/master/3ds/libvorbisidec/PKGBUILD
https://3dbrew.org/wiki/Makerom

## Actualización 0.2 — prueba 3D nativa aislada

El objetivo de fidelidad B1 exige geometría 3D real, no fondos estáticos. La sonda `probe` transforma una escena sintética de 15 cajas (180 triángulos; 540 vértices sin indexar de 28 bytes = 15.120 bytes) a espacio de cámara con una rotación por fotograma. La proyección se realiza en PICA200 con un shader plano y se usa un render target superior de 400×240 con profundidad de 24 bits. La CPU mantiene un array estático y copia el VBO a una reserva lineal hecha una sola vez. No hay `new` ni reservas por fotograma en el código de la sonda; las reservas internas del SDK no se han medido. El rasterizador de escritorio es una implementación de referencia, no parte del ejecutable ARM. No modela el comportamiento exacto de la PICA200 ni sus tiempos. La geometría no incorpora texturas ni animaciones originales. Las dimensiones de la sala, FOV y movimiento son únicamente valores de la prueba, no parámetros del producto final.

Los subsistemas de vídeo/audio de 0.1 permanecen en su ejecutable separado. No se ha validado la convivencia de Citro2D, Citro3D y el reproductor en una escena final. Siguiente punto de integración: renderizado 3D superior y UI táctil inferior en el mismo frame, tras probar los dos ejecutables por separado. Los formatos finales de malla y animación, layout de UI, controles, título CIA y licencia de publicación siguen abiertos. No se han tomado esas decisiones en nombre del usuario.

### Puertas de aceptación

1. Tests C++ en PC y visor funcional (Linux verificado; Windows pendiente).
2. Compilación devkitARM de las dos sondas, sin asumir éxito del workflow.
3. Prueba Azahar: proyección, profundidad, entrada, vídeo, audio y logs. No acredita rendimiento Old 3DS.
4. Inventario de demo si se autoriza; después referencia de la versión completa, con origen y hash registrados.
5. Integración de la sala y primer flujo real documentado; comparación visual y funcional con la versión comercial.
6. Resto de operaciones y rutas verificadas; prueba en Old 3DS real con perfil de frame time, RAM y estabilidad antes de entregar CIA.
