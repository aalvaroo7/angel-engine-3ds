Angel Engine 3DS — instrucciones de desarrollo y continuidad
Última actualización: 17 de diciembre de 2026
Repositorio: https://github.com/aalvaroo7/angel-engine-3ds
Propietario: aalvaroo7
Ruta local utilizada: C:\Users\alvar\VsCode\angel_engine_3ds_v0.3
## Estado actual al 17 de diciembre de 2026

Este bloque actualiza la cronología y las instrucciones históricas que siguen. El ZIP v0.4 de Descargas ya se aplicó sobre 569ca0c. No volver a extraerlo. La rama main avanzó a 4e12d28 durante la sesión. La [ejecución 50093299296](https://github.com/aalvaroo7/angel-engine-3ds/actions/runs/50093299296) compiló ARM, falló en Ubuntu y canceló Windows. La última CI completa correcta sigue siendo 50036754756. El agente no hizo commit ni push.

- La v0.4.1 local añade en campaign/main.cpp una sola malla en RAM lineal, muestreo HID tras la espera, reloj monotónico con reinicio por APT, resumen por fase y escritura del CSV al salir. El perfilador es parcial. El mapa ARM está en build/campaign.map.
- GCC 15.2 detectó posibles índices 6913 y 6914 al probar una malla llena. En include/campaign_scene.hpp se comprueban tres plazas antes de escribir y se actualiza count al final. Se mantienen los avisos como errores y la prueba de desbordamiento.
- El avance del fixture salta entre eventos y conserva la fracción de calor. Se probaron 30 y 60 FPS, intervalos irregulares, averías, muerte y ventanas de puzles. La malla conserva 6912 vértices. Se probaron 73728 combinaciones con máximo de 2064 triángulos. La geometría y los parámetros siguen siendo sintéticos.
- Windows MSVC y Linux GCC 12.2 pasaron CTest 5/5. GCC 15.2 pasó los cinco tests compilados directamente con -O3 -Werror. Compilados all, probe y campaign con devkitARM r68. Ver [pruebas y memoria](docs/V04_VISUAL.md).
- Azahar 2127.1.1 en modo Old, CPU y velocidad 100 %, nativo 1×. Se observaron inicio y cirugía con el parche v0.4 y el inicio de la v0.4.1. Pulsaciones automatizadas muy cortas no siempre se registraron. Se vio el paciente tras entrada manual. No extrapolar tiempos a hardware.
- Siguiente paso local, salir con START y verificar profile-v041.csv en SD, repetir con cirugía y suspensión en Old 3DS y medir RAM total. Pendientes CI del cambio local con autorización de publicación, pruebas prolongadas, referencias y permisos para arte final. No modificar controles, mecánicas, heaps ni metadatos de CIA por defecto.

### Revisión posterior de campaign/main.cpp

La compilación ARM ya pasaba antes del ajuste. Se validan ahora las reservas temporales antes de liberarlas y el programa de vértices antes de buscar proj. make -B campaign correcto, sin cambios de BSS ni de buffers. No se repitió Azahar con este binario. VS Code dispone de perfiles Old 3DS y Host en .vscode/c_cpp_properties.json. Ejecutar make editor-headers en devkitARM r68 para preparar build-sdk y build/probe_shbin.h. Las rutas se verificaron en disco, falta confirmar el panel Problemas. Una consulta vacía de ruta en la primera generación causó una copia parcial del contenedor en build-sdk/gcc. Se detuvo, se limpió el directorio y se regeneró con rutas explícitas. La copia omite archivos existentes, usar una carpeta nueva si cambia la versión del SDK.

### Verificación de IntelliSense (17 de diciembre)

Resuelta la comprobación pendiente: el perfil Old 3DS busca Newlib antes de las cabeceras internas de GCC y declara los tipos y límites enteros consultados con arm-none-eabi-g++ -dM -E. VS Code terminó el análisis sin problemas en el espacio de trabajo. campaign/main.cpp pasó -fsyntax-only -nostdinc -nostdinc++ con las rutas del perfil en devkitARM. Solo cambia el editor, sin impacto en RAM/VRAM.

### HUD de campaña sobre f029c1f

CI de base [50159343222](https://github.com/aalvaroo7/angel-engine-3ds/actions/runs/50159343222) correcta. Cambios locales posteriores: flechas de láser y cursor de sutura centrado sobre la escala, blanco dentro de la ventana del fixture. Sin nuevas reservas de buffers. Se mantiene C3D_FrameRate a 30 con comprobación estática del objetivo. make campaign correcto, CTest Release 5/5. Sin acceso a los fotogramas del enlace C; no se verificó fidelidad ni rendimiento en consola. Comprobar ambos indicadores en Azahar y medir cadencia en Old.

### Referencia MP4 sobre aeafb34 (CI 50161906382 correcta)

Muestreo parcial del MP4 aportado (640×360, 30 fps, 7792 s), no recorrido completo. 21:40 y 43:20: paciente vertical y mecanismo a la derecha. 54:08: ← ↓ ↑; 54:10 y 54:12: ↑ → → ↓ en círculos; 54:14: vista general. Sin evidencia de entradas, reglas o tiempos internos. Adaptación local: brazo lateral con guía provisional y flechas circulares en HUD inferior. La secuencia fija del fixture no cambia. Igual número de cajas y buffers, sin medir coste de dibujo. make campaign correcto. CTest Release falló al contar el eje ámbar nuevo; actualizado el recuento exacto y repetido 5/5. Pendiente comprobar oclusiones, HUD y cadencia en Azahar y Old 3DS.

## Documento de continuidad original

Destino de este documento: guardar como AGENTS.md en la raíz del repositorio y utilizarlo como contexto para un agente de programación en VS Code. No contiene el código fuente completo: el repositorio y los ZIP de cada versión son la fuente del código. Este documento explica su diseño, estado, limitaciones, criterios y procedimiento de continuación.
1. Misión e instrucciones para el agente
Actúa como ingeniero de software senior especializado en ingeniería inversa multimedia, sistemas embebidos, C++20, GPU PICA200 y homebrew para Nintendo 3DS (devkitARM, libctru, citro3d, citro2d, ndsp, tex3ds, picasso). El objetivo es una reimplementación nativa, 3D y fiel de la versión comercial completa de Angel Engine para Old Nintendo 3DS, con un CIA instalable al final. No es un demake 2D/2.5D ni un proyecto basado únicamente en la serie web de terror analógico. No se intenta ejecutar Unity directamente en la consola.

Reglas de trabajo obligatorias:
- Lee este documento, README.md, el código existente y los documentos técnicos antes de modificar nada. Inspecciona git status, rama, commits, últimos resultados de CI y diferencias locales. No sobrescribas trabajo del usuario.
- Mantén la funcionalidad 3D real, la fidelidad al original y la compatibilidad con Old 3DS como restricciones simultáneas. No sacrifiques unilateralmente una de ellas.
- El propietario ha pedido explícitamente que preguntes antes de tomar decisiones de las que no estés seguro. Para una decisión ambigua de arquitectura, arte definitivo, reglas, licencia, distribución, cambios de alcance o compromisos de calidad/rendimiento, presenta alternativas, costes, impacto y recomendación; espera su aprobación. No necesitas preguntar por arreglos mecánicos inequívocos, correcciones de tipos, pruebas o refactorizaciones internas que no cambien requisitos. Si falta evidencia, puedes trabajar sobre infraestructura y fixtures reversibles claramente marcados, sin convertirlos en comportamiento final.
- No inventes datos del juego, capturas, resultados de tests, FPS, recursos ni reglas. Diferencia verificado por observación, documentado por fuente, inferencia, fixture sintético, pendiente. La existencia de una mecánica no acredita sus parámetros.
- Realiza cambios incrementales, fáciles de revisar; conserva los tres targets diagnósticos existentes. No reescribas todo desde cero sin justificar y aprobar el cambio. Cada versión debe tener tests y documentación de lo que se ha comprobado realmente.
- No añadas un motor pesado, scripting en ejecución, dependencias injustificadas, excepciones, RTTI ni asignaciones dinámicas recurrentes en el bucle principal. Usa estructuras de tamaño acotado, tablas constexpr, buffers reutilizados y datos compactos. Se permiten herramientas más pesadas en PC para preparar assets, nunca como dependencia del runtime 3DS.
- No presentes un port completo cuando falten contenido o fidelidad. No digas que un ZIP está compilado para ARM o que funciona en hardware si no hay evidencia. No publiques assets propietarios ni descargues copias no autorizadas. No hagas commits/pushs ni cambies visibilidad/licencia sin autorización del propietario para esa acción.
- Al entregar cambios, informa: archivos modificados, motivo, comandos ejecutados, resultados, presupuesto de memoria, riesgos, decisiones provisionales, tareas pendientes y pasos de reproducción.
2. Decisiones confirmadas por Álvaro
Decisión	Estado
A1: versión comercial completa de Steam	Aprobada. La demo puede servir para investigar, no es el objetivo final.
B1: port fiel, entorno 3D y mecánicas originales	Aprobada. No sustituir por demake.
C: archivos originales	No disponibles a fecha de este documento. No se ha inspeccionado una instalación legítima real.
D: plataforma y pruebas	Tiene Old 3DS; primero quiere probar en su PC Windows con Azahar.
E: distribución	Quiere publicar el proyecto en GitHub; repositorio ya creado y público según consulta anterior de GitHub.
Rendimiento	Controlar RAM y VRAM; bajar de 60 a 30 FPS para mejorar calidad visual.
F/G/H/J/K/L (recursos, permisos, licencia, recreación/importación, mecánicas no documentadas)	No ha escogido definitivamente estas opciones. No dar por aceptadas recomendaciones previas.


Azahar ya está instalado y ha ejecutado la campaña v0.3. No hace falta que el usuario instale devkitARM localmente para cada prueba: la CI genera los binarios. La licencia del código, los permisos de distribución del contenido, el origen de los assets finales, el title ID del CIA y la elección del modo de memoria final siguen pendientes de aprobación/verificación. No usar como licencia un valor elegido por defecto.
3. Pliego técnico original: requisitos que se deben conservar
El documento inicial prompt_ingenier_a_inversa_angel_engine_old_3ds.md establece:
1. Investigación exhaustiva en GitHub, itch.io, SteamDB, YouTube e Internet Archive (archive.org) de builds/prototipos legítimos, recursos preservados, episodios y gameplays. Distinguir el juego indie Unity/Godot del motor C++ homónimo. Reconstruir árbol de decisiones, eventos de terror, secuencias de terminal, códigos y finales con evidencia.
2. Herramientas de PC: UnityPy / AssetRipper si Unity; GDRE Tools solamente si se identifica un paquete Godot pertinente. Inventariar y extraer, cuando haya archivos y derechos, vídeos, imágenes, fuentes, shaders CRT, audio; convertir con FFmpeg y tex3ds. Añadir modelos, animaciones y materiales para cumplir B1.
3. Runtime ultracompacto C++20, máquinas de estados y tablas estáticas, sin excepciones/RTTI ni asignaciones repetidas. Objetivo ARM11 a 268 MHz y 6 MiB de VRAM. No basar el port en capacidades exclusivas de New 3DS.
4. El pliego propone SystemMode: 2 en .rsf, región de aplicación de 96 MiB y repartir 48 MiB de heap convencional + 48 MiB de heap lineal. No aplicar literalmente ese reparto: el ejecutable, stacks, datos y demás memoria comprometida necesitan espacio; la región de aplicación no equivale a heap disponible. Conservar 96 MiB como objetivo de modo ampliado a verificar; mantener compatibilidad estándar mientras sea viable. De momento usar asignación automática de libctru, medir y sólo fijar heaps después de revisar el consumo y la configuración real.
5. No depender de MVD ni de decodificación pesada de MP4 en Old 3DS; usar streaming por bloques SD de ETC1 a 15–20 FPS (o MJPEG software si el benchmark lo justifica), imágenes .t3x y efectos CRT ligeros. No cargar clips completos en RAM. Verificar servicios de hardware y compatibilidad en documentación oficial antes de usar alternativas.
6. Audio Ogg Vorbis por streaming, Tremor (libvorbisidec) y NDSP, con buffers lineales acotados.
7. Pantalla superior 400×240: sala/monitor 3D, operaciones, cámaras y secuencias analógicas. Inferior táctil 320×240: terminal, paneles, herramientas, diales, acciones, minijuegos y archivos. La adaptación final de controles debe documentarse y aprobarse; conservar la jugabilidad original.
8. Entregables: análisis forense y árbol narrativo; pipeline reproducible de extracción y compresión; motor C++20 con doble pantalla, lógica y streaming; CIA probado en Old 3DS, junto con documentación y sistema de compilación.
Presupuesto propuesto (no mediciones ni garantía de disponibilidad)
Recurso	Límite/objetivo
CPU objetivo	ARM11 Old 3DS, 268 MHz; no asumir acceso a todos los núcleos
RAM física consola	128 MiB, compartida con sistema
Región aplicación estándar	64 MiB de referencia; objetivo de uso ≤56 MiB
Región aplicación ampliada	96 MiB de referencia, si metadata/launcher lo permiten; objetivo de uso ≤80 MiB
VRAM física	6 MiB; objetivo de uso ≤5 MiB, sujeto al espacio realmente asignable
Renderizado juego	30 FPS; 33,33 ms por frame
Vídeo	15–20 FPS, sin bloqueo de input/audio
Pantallas	400×240 y 320×240 nativas; estéreo desactivado inicialmente
CPU/GPU	Procurar margen del 15% como objetivo orientativo; no declarar un porcentaje real a partir de tiempos sin calibrar


Usar MiB = 1.048.576 bytes, KiB = 1024 bytes. No confundir memoria lineal con VRAM ni sumarla dos veces al total de RAM. Los objetivos son guardrails iniciales que se pueden ajustar con evidencia y aprobación; nunca superar capacidad efectiva del dispositivo. El modo .3dsx depende del entorno de lanzamiento y no demuestra que un CIA con modo ampliado funcione.

Presupuesto previo orientativo para 96 MiB: código/estado base 8 MiB, modelos 12, texturas en RAM 20, animaciones 8, audio 4, streaming 4, lógica 2, UI 2, buffers gráficos 12, temporales 8, reserva 16. Total 96 MiB; no usar como cuotas reales hasta tener inventario, categorías sin doble conteo y medidas. VRAM tiene presupuesto separado.
4. Cronología y estado verificable
Fecha	Versión/hito	Trabajo y evidencia
16 dic 2026	v0.1	Máquina de estados multimedia, AEV1, streaming SD, prueba Citro2D, audio Tremor/NDSP, scripts Unity. Tests de núcleo en PC. No ARM entonces.
16–17 dic	v0.2	Se confirmó B1. Sonda Citro3D, shader PICA, cámara, brazo, rasterizador de referencia PC, CI. Geometría sintética.
17 dic	v0.3	Investigación de walkthroughs, campaña diagnóstica de seis hitos y cinco puzzles, UI de consola, visor PC, tests. No narrativa ni assets originales.
17 dic	GitHub run 50035716756	Windows y Linux OK; ARM falló por conversión de int a GPU_TEVSRC.
17 dic	GitHub run 50036754756	Corrección subida, compilación exitosa en Windows/Linux/ARM y artefacto 3ds-probes. SHA 569ca0c9c89155a6700bb7e0c08668b41c4417a7.
17 dic	Azahar v0.3	Usuario confirmó que cargan ambas pantallas y contador indica 60 FPS, pero la calidad visual no es satisfactoria. No aportó captura ni RAM/VRAM medida.
17 dic	v0.4	Parche visual de seis archivos: 30 FPS, geometría más detallada, HUD, métricas básicas, cache de escena. Tests host 3/3, sin validación ARM o hardware de esta versión.


Comprobación para este handoff: se consultaron las últimas ejecuciones GitHub. La última correcta disponible sigue siendo 50036754756, v0.3 corregida. No se observa un run posterior de v0.4. No asumir que el ZIP ya se aplicó en el PC del usuario. También se reejecutaron localmente los tests host de v0.3 con parche v0.4 aplicado: 3/3 aprobados; el test de campaña devolvió 2064 triangles / 2304 capacity; mesh=193544 bytes, state=136 bytes, 12 pacientes/74 lesiones de fixture. No se ha compilado v0.4 para ARM en esta sesión. El árbol de archivos y las APIs descritas se han contrastado con los ZIP y el código del repositorio v0.3.
Archivos entregados en ChatGPT (nombres originales)
- angel_engine_3ds_v0.1.zip, angel_engine_3ds_v0.2.zip, angel_engine_3ds_v0.3.zip: snapshots de código de las distintas versiones; el ZIP v0.3 original no incluye necesariamente la corrección subida después.
- angel_engine_v0.4_visual_update.zip: parche, no repositorio completo. Extraer sobre la raíz de la v0.3 corregida, no en otra carpeta vacía ni sobre una versión más reciente sin revisar diff.
- ae04_preview.png: previsualización del renderizador de referencia PC, no captura real de la 3DS ni del juego comercial.
Este handoff no copia los ZIP al repositorio, ni modifica el repositorio remoto, ni presupone que los ZIP existan dentro del workspace de VS Code. Utiliza los archivos locales ya descargados o pide el ZIP si falta.
5. Identificación del juego y reconstrucción forense
El juego objetivo se identificó en la investigación previa como Angel Engine, Steam AppID 4173750, demo 4374740, publicación 6 de marzo de 2026, HMS Studios y Black Lantern Collective; SteamDB indicaba Unity, IL2CPP y Burst. No se obtuvo el código fuente original, ni una build archivada legítima verificada. El framework C++ massivedanger/angel-engine es otro proyecto. La serie web original y el juego son obras distintas del mismo universo; no sustituir automáticamente escenas de uno por otro.

Fuentes de la investigación anterior (volver a verificar en caso de discrepancia; no se ha repetido una búsqueda externa completa al preparar este handoff):
- Steam: https://store.steampowered.com/app/4173750/ y https://store.steampowered.com/app/4374740/
- SteamDB: https://steamdb.info/app/4173750/depots/
- Logros: https://steamcommunity.com/achievements/4173750
- Alpha Beta Gamer, A: https://www.youtube.com/watch?v=_ASgUqSPDlo — recorrido editado, recorta operaciones y añade voz propia a la terminal; no usarlo como prueba del recuento de pacientes ni como audio original.
- BENG, B: https://www.youtube.com/watch?v=50vlWaxwV3Q — anunciado como recorrido íntegro sin comentarios; se verificaron los capítulos, no la ausencia real de cortes.
- The Pooh, C: https://www.youtube.com/watch?v=rNpFCqK3Emo — anunciado completo, duración publicada 2:09:53; no analizado fotograma a fotograma.
- Reseña: https://www.startmenu.co.uk/home/review-angel-engine
- Transcripción automática de un directo: https://www.twitchtranscripts.com/channel/lirik/2717186613 (tramo 04:37–05:00; puede contener errores).
- Guías comunitarias: https://www.angelengine.wiki/es/guides/angel-engine-walkthrough/ y https://www.angelengine.wiki/es/guides/angel-engine-surgery-minigames/
- Framework C++ no relacionado: https://github.com/massivedanger/angel-engine
Cronología obtenida de capítulos, no de observación audiovisual exhaustiva
Hito	Vídeo A	Vídeo B	Evidencia preliminar
Introducción	00:00	00:00	Tutorial/contexto
Operación 1	05:21	03:54	Tratamiento
Intervalo 1	08:08	—	Terminal/narrativa
Operación 2	16:11	09:22	Fusibles
Intervalo 2	19:03	—	Narrativa
Operación 3	24:54	22:17	Agua bendita y calibración
Intervalo 3	28:09	—	Narrativa
Operación 4	34:48	42:16	Cortes eléctricos
Intervalo 4	37:50	—	Narrativa
Operación 5	42:17	1:06:53	Complejidad creciente
Intervalo 5	45:15	—	Narrativa
REDACTED	48:13	1:29:15	Fase avanzada
Final	55:47	1:37:12	Checkpoint final observado en capítulos


Las marcas son posiciones del vídeo, no duración de las operaciones. Un recorrido editado no prueba que falten o sobren ramas. Se documentó la existencia de brazo mecánico, sedación, jeringa, láser, laberinto, sutura, posibles puzzles de memoria, fusibles, energía, oxígeno, calor, controles invertidos, terminal/cuentas, amenaza y muertes. No se conocen todas las reglas, la quinta técnica exacta, cantidades de pacientes, contraseñas, tiempos, diálogos, variantes ni finales.
Cómo hacer la investigación restante de verdad
- Fijar versión/parche/dificultad del juego. Priorizar B y C para cobertura y A como índice. Inspeccionar audiovisual minuto a minuto cuando el acceso permita hacerlo; si sólo se accede a metadatos o transcripciones, declararlo. No fingir que se vieron imágenes o vídeos completos.
- Usar docs/OBSERVATIONS_TEMPLATE.csv, docs/EVIDENCE.csv, docs/FEATURE_STATUS_V3.csv y docs/WALKTHROUGH_V3.md. Añadir una fila por evento: identificador, build, fuente, intervalo, estado antes/después, input, resultado, UI/asset, tiempo observado, regla candidata, confianza, contradicciones. Guardar evidencia visual para referencia interna sólo cuando proceda; no redistribuir capturas ni grabaciones del juego.
- Desglosar cada paciente y cada operación; registrar layout, herramientas, generación de lesiones, movimiento real del brazo, selección, timers, consumo de anestesia, fallos y recuperación, minijuegos y condiciones de victoria/muerte. Contrastar dos recorridos y separar comportamiento observado de reglas internas inferidas. Repetir alternativas con copia legítima cuando se disponga.
- Diseñar un grafo narrativo dirigido: nodo, tipo de escena, precondiciones, elecciones, eventos, recursos, estados persistentes, destino, final, referencias. Registrar caminos de fracaso/reintento. Los nodos sin evidencia quedan UNKNOWN, no se rellenan con ficción. Obtener diálogos y audiovisuales mediante permisos/importación, no mediante copia indiscriminada.
- Convertir a tablas compactas sólo después de validar. Añadir pruebas que reproduzcan las entradas observadas; no confundir un test que cumple los parámetros inventados del fixture con prueba de fidelidad al original.
6. Arquitectura actual y mapa del código
No hay un único ejecutable que integre ya todo. Se conservan tres targets separados para validar cada subsistema. El prototipo jugable actual es campaign, no el target all.
angel-engine-3ds/
├── .github/workflows/build.yml   # CI Windows/Linux/ARM
├── Makefile                     # toolchain devkitARM, tres targets y CIA experimental
├── CMakeLists.txt               # compilación host, tests y bibliotecas compartidas
├── include/
│   ├── core.hpp                 # FSM multimedia y lector AEV1
│   ├── audio.hpp                # audio mono Tremor/NDSP
│   ├── probe.hpp                # tipos geométricos, VBO, cámara, malla fija
│   ├── campaign.hpp             # lógica de campaña, Fixture, estados, puzzles
│   └── campaign_scene.hpp       # construcción geométrica de la sala y paciente
├── source/main.cpp              # runtime multimedia Citro2D (all)
├── probe/
│   ├── main.cpp                 # sonda gráfica Citro3D (probe)
│   └── probe.v.pica             # shader de vértices PICA200
├── campaign/main.cpp            # backend 3DS y HUD de campaña (campaign)
├── host/
│   ├── reference.hpp            # rasterizador CPU, perspectiva, profundidad, clipping
│   ├── bridge.cpp               # API C para la sonda
│   ├── viewer.py                # visor Tk de la sonda
│   ├── campaign_bridge.cpp      # API C para la campaña compartida
│   └── campaign.py              # visor Tk de campaña PC
├── tools/
│   ├── embed_shader.py          # SHBIN -> header C++ alineado
│   ├── inventory_unity.py       # inventario CSV de assets locales
│   ├── export_unity.py          # exportación de recursos Unity seleccionados
│   └── pack_video.py            # FFmpeg + tex3ds -> AEV1
├── tests/
│   ├── core_test.cpp            # FSM y archivos AEV1
│   ├── probe_test.cpp           # cámara, geometría, rasterizado
│   ├── campaign_test.cpp        # campaña, fallos y capacidad gráfica
│   ├── RESULT.txt
│   └── RESULT_V3.txt
├── docs/                       # evidencia, arquitectura y estado
├── run_windows.ps1
├── .gitignore
└── README.md
6.1 Núcleo multimedia (v0.1)
ae::Machine y ae::Clip en include/core.hpp son independientes de 3DS. La máquina usa constexpr Edge graph[], estados Idle, Playing, Paused, Ended, Error; los eventos son Start, Pause, Resume, Finish, Fail, Reset. valid_graph() verifica que no se repitan pares estado/evento. Clip posee un FILE*, valida formato y tamaño y lee sólo el fotograma solicitado, con acceso secuencial cuando puede. No copia objetos ni carga el vídeo completo. frame_at(ms, fps) calcula posición temporal sin flotantes.

source/main.cpp abre sdmc:/3ds/angel_engine_3ds/test.aev y opcionalmente test.ogg. Inicializa C3D/C2D, dos render targets, buffer de texto y textura GPU_ETC1. Lee un fotograma al staging estático alineado, copia a la textura después de C3D_FrameBegin(C3D_FRAME_SYNCDRAW), hace C3D_TexFlush, dibuja arriba a 400×240 y el panel abajo. A reproduce/pausa; B reinicia; START sale. Hay líneas CRT sencillas. No sincroniza aún audio/vídeo con un reloj maestro robusto; hay que probar pausas, final, retraso de SD y frames perdidos. NDSP puede no inicializarse y en ese caso el modo de prueba no tiene audio.

include/audio.hpp implementa un stream de una sola pista mono a 22050 Hz, sin streams encadenados. Tremor ov_open, ov_read, ov_clear; NDSP canal 0, PCM16 mono; 3 × 2048 × 2 = 12288 bytes de PCM lineal más los costes del decodificador. pump() rellena buffers libres/terminados y llama a DSP_FlushDataCache antes de ndspChnWaveBufAdd. No confundir 12 KiB con el consumo total de audio. Faltan mezclador/canales, contadores de underrun, distinción EOF/error, manejo de suspensión y sincronización. En consola real puede ser necesario tener el firmware DSP configurado legítimamente; no distribuirlo con el proyecto.
6.2 Motor 3D (v0.2)
ae::probe::Vec, Color, Vertex (7 floats, 28 bytes), Box, Mesh y Pose viven en include/probe.hpp. append() convierte cajas en 36 vértices/12 triángulos con colores modulados por cara. build() agrega sala de prueba y brazo, aplica yaw de cámara. No son modelos del original.

El backend probe/main.cpp crea render target superior (orden interno 240×400 por orientación del framebuffer), VBO lineal, shader DVLB_ParseFile, atributos posición float3 y color float4, proyección Mtx_PerspTilt (FOV 65°, near 0.1, far 30), depth test GPU_GREATER con clear a 0 y culling desactivado. La orientación y el depth test deben contrastarse antes de cambiarlos. probe/probe.v.pica transforma posición por matriz proj y pasa color; picasso lo compila y tools/embed_shader.py produce build/probe_shbin.h alineado a 4 bytes. No hay texturas o iluminación real por fragmento todavía. Hay un rasterizador PC de referencia que recorta near plane y usa z-buffer; no simula rendimiento ni todas las particularidades de PICA200.
6.3 Campaña (v0.3)
ae::campaign::Game en include/campaign.hpp contiene el estado completo de la simulación. route es un std::array<Milestone,6> con nombre, flags y timestamps A/B. Fixture separa las reglas inventadas para probar del conocimiento documentado. Phase incluye Intro, Terminal, Surgery, Puzzle, Cooldown, Dead, End. dispatch(Command) procesa input, tick(dt_ms) timers y fallos, begin_operation/`begin_patient` reinician, complete_puzzle trata una lesión y advance recorre pacientes y etapas. describe compone el texto host. Tool enumera Syringe, Laser, Maze, Sewing, Sequence.
Intro -> Terminal -> Surgery <-> Puzzle -> Cooldown
                     |          |           |
                     +----------+-----------+--> Dead -> reintento
                                     Cooldown -> siguiente paciente
                                              -> Terminal de siguiente hito
                                              -> End (checkpoint, no final original)
Datos sintéticos, no usar como reglas verificadas: pacientes por etapa 1 + stage/2, lesiones 3 + stage, 12 pacientes/74 lesiones en total, cuadrícula 3×3, código stage+1 (1–6), selección de herramientas determinista, tiempos de sedación 80 s, oxígeno 25 s, amenaza 18 s, disparadores de fusible/calibración/energía/amenaza a 20/27/33/45 s, calor y tolerancia con valores de Fixture. Minijuegos: nivel de jeringa objetivo 3; cuatro flechas del láser hacia arriba; pequeño laberinto 4×4; tres aciertos de sutura entre 450–850 ms de pulso de 1 s; secuencia U/R/D/L. Son sustitutos de diagnóstico. Game mide 136 bytes en el host probado, sin heap propio. El resto del runtime sí tiene asignaciones iniciales y otros consumos.

La v0.3 genera una sala y un paciente de cajas, marcadores de herida y un brazo en coordenadas discretas. campaign/main.cpp dibuja arriba y usa consola de texto abajo. host/campaign_bridge.cpp exporta ae_campaign_command, ae_campaign_tick, ae_campaign_status, ae_campaign_frame para la UI Tk. El host y 3DS comparten lógica y geometría. El host no usa el HUD Citro2D ni reproduce vídeo del juego; sirve para desarrollo y pruebas de regresión.

Controles provisionales: cruceta para navegación/brazo/puzzles; A confirma; B cancela/reintenta; X herramienta; Y anestesia; L fusible; R calibración; pantalla inferior y≥200: izquierda energía, centro agua bendita, derecha descarga de calor; SELECT reinicia y START sale. En PC: flechas, A/B/X/Y, F/C/P/H/D, N, Esc. No son necesariamente los controles del port definitivo. En la UI de láser se escribió L/R como abreviatura de izquierda/derecha: aclarar que corresponde a cruceta, no a gatillos físicos L/R, que se reservan a otras acciones.
6.4 Actualización v0.4 (parche de seis archivos)
Archivo del parche	Cambio
campaign/main.cpp	Citro3D + Citro2D, doble pantalla gráfica, limitador, telemetría básica, cache VBO.
include/probe.hpp	Capacidad de Mesh elevada a 6912 vértices, 2304 triángulos. Afecta a los consumidores de esta cabecera.
include/campaign_scene.hpp	Sala clínica procedural, paciente low-poly, monitores, mobiliario, brazo, retícula, efectos de apagón/amenaza, scene_key().
Makefile	Enlaza también -lcitro2d para el ejecutable de campaña.
tests/campaign_test.cpp	Cobertura geométrica de 512 máscaras de lesión × 9 posiciones de brazo, comprobación de cache y capacidad.
docs/V04_VISUAL.md	Cambios, medidas host y limitaciones.


- C3D_FrameRate(30.f) después de inicializar bibliotecas; C3D_FRAME_SYNCDRAW en el loop. No usar sleep arbitrario ni bajar la velocidad global del emulador para fingir 30 FPS. El objetivo es renderizar a 30 manteniendo velocidad lógica real.
- scene_key() codifica máscara de heridas, x/y, visibilidad del paciente, apagón, fusible y amenaza. Si no cambia, reutiliza la malla y el VBO; tras cambios, memcpy y GSPGPU_FlushDataCache. Cuidado: si una nueva animación o estado altera la geometría, actualizar el key o separar buffers estáticos/dinámicos; si no, la escena quedará desactualizada.
- La GPU dibuja el escenario 3D y luego el HUD. setup_3d() restablece shader, atributos, buffers, seis texenv, culling y profundidad porque Citro2D cambia estado gráfico. C2D_Prepare, C2D_SceneBegin, C2D_Flush para el HUD. Verificar los estados al alternar C3D/C2D y si el frame realmente llega a las dos pantallas.
- Metrics muestra FPS de frames enviados, VRAM libre, memoria lineal libre y tamaño de región de aplicación. También mantiene vram_min internamente, pero no es un sistema completo de máximos o presupuesto. No mide heap normal, RAM total viva, tiempos P95 ni underruns. La etiqueta de VRAM libre no significa consumo de VRAM.
- Geometría procedural sin texturas, UV ni animaciones originales. Máximo observado 2064 triángulos en tests, capacidad 2304. Cada array de vértices completo 193536 bytes (~189 KiB); la estructura Mesh completa mide 193544 bytes en x64. VBO lineal 193536 bytes. Ambos suman ~378 KiB de RAM, no VRAM. Cálculo nominal de dos render targets RGBA8 + D24S8: (400×240 + 320×240)×8 = 1382400 bytes ≈1.32 MiB; verificar formato efectivo Citro2D y overhead. No es el total de VRAM ni una medición.
- El paso 60→30 no debe modificar temporizadores ni resultados. Revisar tick() porque actualmente recorta dt a 100 ms y calcula calor mediante división entera por tick, lo que puede provocar diferencias entre frecuencias; introducir acumuladores o timestep fijo probado, manejar suspensión sin penalizar y separar input/simulación/render. No alterar parámetros del original por comodidad. Añadir tests a 30/60 FPS y jitter.
- No todos los estados visuales se cubrieron exhaustivamente, y append() puede omitir geometría cuando se llena. Añadir un contador/flag de overflow y tests con blackout, amenazas y nuevas mallas, en vez de aceptar truncamiento silencioso. No utilizar el aumento de capacidad como licencia para cargar modelos arbitrariamente pesados.
7. Pipeline multimedia y de assets
Formato AEV1 existente
Encabezado binario de 24 bytes little endian: magic AEV1 (4 bytes), cinco uint32_t: ancho 512, alto 256, FPS (15 o 20), número de frames, bytes por frame (65536). ETC1 son 4 bits/píxel, por eso 512×256/2 = 65536. El packer genera 400×240 con letterbox y después estira a 512×256 para la textura; el runtime restaura relación de aspecto. No confundir resolución visible con dimensión de textura. Valida tamaño exacto, índices, cabecera y límite de offset firmado 32 bits; divide clips largos si exceden ~2 GiB.

A 15 FPS: 983040 bytes/s (0.9375 MiB/s), 56.25 MiB/min. A 20 FPS: 1310720 bytes/s (1.25 MiB/s), 75 MiB/min, más 24 bytes de cabecera y audio. Es una elección CPU/SD/espacio: acceso simple con casi nada de decodificación CPU, pero ocupa mucho disco. Medir SD real y evaluar alternativas si no cumple. No cargar todas las texturas ni los frames de la campaña simultáneamente.
Comandos ya soportados por los scripts (PC)
py -3 -m pip install UnityPy
py -3 tools/inventory_unity.py "C:\ruta\legal\Angel Engine_Data" asset-inventory.csv
py -3 tools/export_unity.py "C:\ruta\legal\Angel Engine_Data" extracted --types Texture2D Sprite AudioClip Font TextAsset Shader
py -3 tools/pack_video.py "original\clip.mp4" "sd\3ds\angel_engine_3ds\test.aev" --fps 15 --quality medium
ffmpeg -i "original\clip.mp4" -vn -ac 1 -ar 22050 -c:a libvorbis -q:a 3 "sd\3ds\angel_engine_3ds\test.ogg"
Requiere FFmpeg y tex3ds en PATH para pack_video.py; crea el directorio de salida si falta. Equivalencia del perfil real de vídeo del script:
ffmpeg -i clip.mp4 -an -vf 'fps=15,scale=400:240:force_original_aspect_ratio=decrease,pad=400:240:(ow-iw)/2:(oh-ih)/2,scale=512:256,setsar=1,format=rgb24' '%08d.png'
tex3ds -f etc1 -q medium -r -o frame.bin 00000001.png
El script escribe cabecera y concatena los frames raw, valida exactamente 65536 bytes, usa directorio temporal y renombra archivo temporal al terminar. No se ha verificado con tex3ds real en este handoff. El perfil de Ogg es compatible con los requisitos del Audio actual; probar con los recursos de prueba autorizados antes de importar todo. Para imágenes estáticas investigar .t3x / Tex3DS_TextureImport y atlas comprimidos ETC1/ETC1A4 cuando requieran alfa; validar CLI y formato con versión instalada. No confundir raw ETC1 con contenedor .t3x.
Extracción y preparación de recursos: trabajo pendiente
inventory_unity.py registra nombre de fichero, path_id, tipo, nombre y status mediante UnityPy. export_unity.py registra manifest CSV y usa nombre estable derivado de fichero/path_id; exporta texturas/sprites PNG, samples de audio, fuentes, text assets y shaders si son soportados. No extrae correctamente todos los formatos, escenas, VideoClip, mallas, skins ni animaciones. Verificar contenedor real de cada sample (no asumir que la extensión .wav escrita actualmente garantiza WAV). Fijar versiones de UnityPy/AssetRipper después de pruebas reproducibles. Para IL2CPP, inventariar metadatos/escenas disponibles y observar comportamiento; no suponer que se recupera código fuente original.

Cuando haya una copia legítima o autorización: documentar versión, hashes, origen y derechos; inventariar assets; relacionar path IDs con escenas; preparar mallas indexadas, UV, texturas, atlas, LOD si necesario, animaciones comprimidas; convertir con herramientas PC y un packer propio determinista. Establecer formatos binarios versionados, tamaños máximos, tablas de offsets, checks de integridad, errores y carga por escena. No depender en 3DS de UnityPy, AssetRipper, Python, Blender o FFmpeg. Mantener el original fuera de Git y los datos generados también salvo autorización o fixtures propios. El mecanismo de extracción/importación final y la redistribución deben ser aprobados.

Referencias técnicas a consultar según versión: https://github.com/K0lb3/UnityPy, https://github.com/AssetRipper/AssetRipper, https://github.com/devkitPro/tex3ds, https://github.com/devkitPro/3ds-examples, https://github.com/devkitPro/libctru, https://github.com/devkitPro/citro3d, https://github.com/devkitPro/citro2d, https://www.3dbrew.org/wiki/Memory_layout.
8. Compilar, probar y actualizar (flujo real del proyecto)
8.1 Antes de cambiar el código en VS Code / PowerShell
cd "C:\Users\alvar\VsCode\angel_engine_3ds_v0.3"
git status --short
git branch --show-current
git remote -v
git log -5 --oneline
git fetch origin
git diff
Si la copia está limpia y no hay commits locales divergentes: git pull --ff-only origin main. Si hay cambios locales, preservarlos y resolverlos con el usuario, no hacer git reset --hard ni force push. Si git diff deja (END), pulsar q o usar git --no-pager diff. No volver a git init ni git remote add origin: ya está creado y conectado.

Si v0.4 aún no está aplicada, comprobar que existe el ZIP local y que la base es la v0.3 corregida. Revisar su contenido, extraer sobre esa base y revisar diff. No repetir sobre trabajo más nuevo.
Expand-Archive -Path "$HOME\Downloads\angel_engine_v0.4_visual_update.zip" -DestinationPath "." -Force
git --no-pager diff --stat
git --no-pager diff
8.2 Tests host (opcionalmente en PC; CI los realiza)
cmake -S . -B build-host -DCMAKE_BUILD_TYPE=Release
cmake --build build-host --config Release
ctest --test-dir build-host -C Release --output-on-failure
# Si se usa generador Visual Studio y Python con Tk:
py -3 host/campaign.py build-host/Release/ae_campaign.dll
Linux: cmake -S . -B build-host -DCMAKE_BUILD_TYPE=Release, cmake --build build-host -j2, ctest --test-dir build-host --output-on-failure, python3 host/campaign.py build-host/libae_campaign.so. CMake usa C++20, /W4 /GR- /UNDEBUG en MSVC, y -Wall -Wextra -Werror -fno-rtti -fno-exceptions -UNDEBUG fuera de MSVC. No desactivar asserts para lograr un test verde. run_windows.ps1 ya existe si se prefiere ese script. La CI v0.3 verificó los targets Windows/Linux, no implica que la UI Tk se haya probado manualmente en Windows.
8.3 CI y ARM
.github/workflows/build.yml: triggers push, pull_request, workflow_dispatch, permisos contents read. Jobs host con matriz Ubuntu/Windows y arm en devkitpro/devkitarm:latest. Instala 3ds-dev 3ds-libvorbisidec 3ds-libogg, ejecuta make -j2 all probe campaign, sube 3ds-probes. Evitar actualizar toolchain sin motivo; registrar sus versiones y fijar tag/digest reproducible tras validar. En la compilación exitosa de v0.3, el entorno ARM incluía devkitARM r68, GCC 16.1, libctru 2.7.0, Citro3D 1.7.1, Citro2D 1.7.0 y tex3ds 2.3.0 según logs del workflow inicial. La imagen latest puede variar.

Makefile importa $(DEVKITARM)/3ds_rules, define -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -std=gnu++20 -O2 -mword-relocations -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions; link -specs=3dsx.specs -Wl,--gc-sections. 3dsxtool convierte ELF a 3DSX. No usar instrucciones ARMv7/NEON ni dependencias exclusivas New 3DS.
# En entorno devkitPro (no PowerShell sin toolchain)
dkp-pacman -S --needed --noconfirm 3ds-dev 3ds-libvorbisidec 3ds-libogg
make -j2 all probe campaign
# Sólo campaña:
make -j2 campaign
Target	Resultado	Finalidad
all	angel_engine_3ds.3dsx	Vídeo/audio diagnóstico
probe	angel_engine_3d_probe.3dsx	GPU 3D diagnóstico
campaign	angel_engine_campaign.3dsx	Campaña jugable experimental


Corrección real del primer fallo ARM: en probe/main.cpp y campaign/main.cpp la API requiere argumentos enum GPU_TEVSRC, no enteros. Cambio aplicado y validado en CI:
C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR,
              GPU_PRIMARY_COLOR, GPU_PRIMARY_COLOR);
No introducir -fpermissive para ocultar el error. Los avisos LF/CRLF de Windows no impidieron compilar. El primer run fallido fue 50035716756; el siguiente correcto 50036754756. No confundir fallos de build con los avisos de Node de las GitHub Actions. Leer primer error de compilación y revisar todos los archivos afectados antes de reintentar.

Si el usuario autoriza subir cambios, usar staging explícito tras revisar git diff, y luego commit/push:
git add campaign/main.cpp include/probe.hpp include/campaign_scene.hpp Makefile tests/campaign_test.cpp docs/V04_VISUAL.md
git commit -m "v0.4 - Visual improvements and 30 FPS performance target"
git push
GitHub Actions: https://github.com/aalvaroo7/angel-engine-3ds/actions ; último run correcto confirmado: https://github.com/aalvaroo7/angel-engine-3ds/actions/runs/50036754756. Descargar 3ds-probes del run correspondiente al commit que se quiere probar, no reutilizar el binario viejo sin comprobar. Extraer y abrir angel_engine_campaign.3dsx con Azahar, File → Load File. Los artifacts de PC contienen DLL/SO y scripts, no necesariamente un EXE instalable. Revisar contenido del ZIP y SHA del run.
8.4 Azahar y Old 3DS
Azahar ya está instalado. Ajustes recomendados: Old 3DS (New 3DS desactivado), CPU Clock 100%, speed limit 100%, resolución interna 1× nativa, sin escalado/filtrado de texturas de mejora, sin estereoscopía. Nombres de menús pueden variar. No ajustar CPU ni velocidad para simular una mejora de FPS. El Administrador de tareas muestra memoria del proceso de Windows, no RAM/VRAM del invitado emulado.

Prueba manual de campaña: introducir código de fixture, pasar a cirugía, recorrer nueve posiciones, probar herramientas y puzzles, fusible/calibración/apagón/amenaza, muerte y reintento, completar etapas. Comparar capturas nativas antes/después, registrar FPS de render y velocidad global por separado. Registrar si falta algún objeto, pantalla negra, UI incorrecta, parpadeos o glitches. Capturar al inicio, en operación y con estrés de vídeo/audio cuando se integren. En v0.3 sólo se confirmó ambas pantallas y 60 FPS; el propietario indicó mala calidad visual, no se puede deducir si es estética o fallo de render sin capturas. No dar por resuelto hasta ver v0.4.

Old 3DS física es el criterio final: Azahar valida arranque y cierta funcionalidad, pero sus tiempos, SD, GPU, DSP y asignaciones no garantizan los reales. Probar primero .3dsx con Homebrew Launcher compatible y luego CIA con metadata aprobada. No asumir CFW/FBI instalado ni recomendar cambios del sistema sin confirmar el entorno.
9. Performance-first: trabajo técnico prioritario
La v0.4 es una actualización visual con telemetría parcial, no el profiler completo prometido. Antes de escalar los recursos, implementar un módulo de diagnóstico independiente (include/profiler.hpp u organización equivalente previa revisión) con buffers fijos y coste medido:
- RAM: región de aplicación efectiva y límites; memoria comprometida por código/datos/BSS/stacks, heaps normal y lineal, bloques propios, máximos, temporales. Instrumentar alloc/free de subsistemas y revisar APIs de libctru/newlib disponibles, mapa ELF y diferencias de base; no presentar el uso de toda la región de sistema como uso del proceso. Reportar explícitamente métricas parciales cuando no pueda medirse el total.
- VRAM: vramSpaceFree() antes y después de inicialización, en escenas y máximo observado; registrar bytes nominales de render targets/texturas, alineación y fallos de reserva. No inferir el uso exacto mediante 6 MiB - free sin comprobar el pool efectivo y memoria reservada por librerías/sistema. Registrar total usable inicial y deltas.
- RAM lineal: linearSpaceFree(), baseline, mínimos y asignaciones propias. No contarla dos veces. Monitorizar también fragmentación (espacio libre no garantiza bloque contiguo suficientemente grande).
- CPU/GPU: tiempo de lógica, construcción de malla, streaming, envío y espera; C3D_GetProcessingTime(), C3D_GetDrawingTime(), C3D_GetCmdBufUsage() tras verificar contrato/unidades de la versión; tiempos de frame media/P95/P99/max, frames por segundo reales, dropped frames; no etiquetar como % CPU/GPU sin interpretación válida. Separar tiempo de VBlank/espera del trabajo activo. Contador de triángulos, draw calls, texturas y bytes subidos.
- SD/audio/vídeo: bytes/s, latencia máxima, cola audio y underruns, frames perdidos, errores de lectura/decodificación, tiempo de carga. Escribir logs CSV en SD a baja frecuencia o al finalizar prueba, evitando I/O por frame. Usar métricas explícitas para features ausentes, no ceros engañosos.
- Tests de estrés reproducibles: escena vacía, máxima complejidad, todas lesiones, fallos simultáneos, carga/descarga repetida, campañas completas, suspensión/reanudación, SD lenta, audio/vídeo concurrente y errores de assets. Medir versión y configuración. Soak test de al menos 30 minutos como objetivo propuesto, revisar si hay memoria creciente o cuelgues. Añadir checks de presupuestos para tamaños de assets y mallas en CI.
Formato de CSV propuesto: build,device,mode,scenario,t_ms,fps,frame_ms,logic_ms,cpu_submit_ms,gpu_ms,triangles,draw_calls,heap_live_bytes,linear_free_bytes,vram_free_bytes,app_region_bytes,sd_bytes,audio_underruns,video_dropped,allocation_failures. Marcar NA cuando no exista métrica fiable. Guardar máximos y reporte agregado por escena. No es necesario añadir librerías pesadas. El panel de diagnóstico debería poder ocultarse y activarse con un control aprobado.

Criterios iniciales de aceptación: arranque y operación estable en Old 3DS, sin fallos de asignación, sin overflow de mallas ni corrupción de assets, uso total de RAM por debajo del presupuesto aprobado (con picos), VRAM por debajo del presupuesto aprobado, 30 FPS estables con pacing de 33.33 ms y margen de trabajo activo, audio sin underruns en condiciones representativas, ninguna fuga observada. No se considera cumplido sólo por compilar ni por un contador medio de FPS en emulador. Definir umbrales de percentiles/duración con propietario después de obtener baseline física.
10. Cómo alcanzar un port visual y jugable fiel
Enfoque incremental (propuestas, no decisiones definitivas de arte)
1. Validar v0.4 en CI/Azahar y revisar screenshot. Si 30 FPS no se cumple, investigar primero pacing y estados de Citro2D/Citro3D; si se ve mal, distinguir bug (color, profundidad, cámara, orientación) de falta de texturas/arte. No subir polígonos a ciegas.
2. Instrumentar presupuesto y tiempos, y obtener baseline Old 3DS. Asegurar la lógica independiente de FPS y agregar tests de regresión. Mantener resolución nativa 1× y 30 FPS objetivo.
3. Reconstruir escena original a partir de evidencia: cámara y FOV, proporciones, layout, iluminación, materiales, paciente, brazo, equipo, UI. Definir una escena de referencia comparativa. Si no hay activos ni permiso, preguntar por recreación propia vs importación legítima. Las mallas procedurales actuales se mantienen como fixture, no arte final.
4. Mejorar imagen con mayor relación calidad/coste: texturas ETC1, atlas, colores/iluminación horneada, geometría indexada y compartida, separación malla estática/dinámica, UV y materiales simples, animación de brazo, reducir overdraw y draw calls. Probar una cosa cada vez. Evitar shaders postprocesado a pantalla completa, alpha costoso, render targets adicionales y alta densidad poligonal sin benchmark. Mantener 3D real; los efectos CRT son complemento, no sustitución de juego.
5. Completar reglas verificadas, navegación, puzzles, eventos, amenazas, terminal, progresión, persistencia, accesibilidad y dificultad; validar con las observaciones y el usuario. Sustituir Fixture por datos versionados del port solamente cuando estén contrastados. Añadir un modo diagnóstico separado del producto jugable.
6. Integrar source/main.cpp como subsistema de la campaña, no duplicar bucles/servicios: centralizar init/shutdown, gestor de escenas, renderer, audio, vídeo, input, eventos, recursos y guardado. Carga/desalojo por escena, budgets, scheduler cooperativo; decidir entre hilo de I/O y lectura incremental por perfil y API. Reloj común para audio, vídeo y narrativa. Tests de transiciones de escena y memoria concurrente.
7. Introducir narrativa y multimedia autorizados, archivos/cuentas y finales verificados. Añadir traducción si procede sin inventar contenidos ni eliminar rutas. Generar manifest con procedencia, hash, versión y condiciones de distribución de cada asset.
8. Empaquetar CIA, validar región y modo de memoria, rendimiento en Old 3DS real, compatibilidad del proceso de importación y documentación pública.
La calidad visual a 30 FPS no se obtiene automáticamente por reducir FPS. En Azahar se vieron 60 FPS con una escena muy simple; ese dato no permite calcular cuánto detalle adicional cabe en Old 3DS. Priorizar identidad visual (composición, texturas, lighting, UI) y optimizar coste por escena. El objetivo de 30 FPS permite 33.33 ms de frame en lugar de 16.67, pero debe medirse trabajo activo y no sólo tiempo de espera.
Roadmap propuesto y criterios de salida
Versión	Resultado esperado	Condición de aceptación
v0.4 / v0.4.1	Validación visual y build ARM del parche	CI verde, screenshots arriba/abajo, input/30 FPS comprobados en Azahar, errores documentados.
v0.5	Profiler completo y texturas/materiales iniciales si hay margen	Baseline y logs; prueba en hardware real; validación del formato de texturas.
v0.6	Sala/modelos/animaciones basados en referencias	Comparación con el juego, arte y origen aprobados, sin exceder presupuestos.
v0.7	Mecánicas y reglas contrastadas; CRT/UI	Tests con eventos observados y rendimiento; dudas explícitas.
v0.8	Narrativa, recursos, streaming integrado	Cobertura de ramas y finales con evidencia y derechos; audio/vídeo estable.
v0.9	Optimización, compatibilidad, QA	Pruebas de estrés, fugas, carga/guardado, campaña, Old 3DS.
v1.0	Port publicable	Fidelidad validada, CIA reproducible, licencia/derechos resueltos, documentación, pruebas hardware.


La numeración es orientativa; no promete que se completará en un plazo concreto. El bloqueo de obtener assets/datos originales puede obligar a mantener un prototipo o detener ciertas fases, no autoriza a presentar aproximaciones como originales.
11. CIA, publicación y seguridad de assets
El target cia actual de Makefile es experimental: depende de $(TARGET).elf, que corresponde a angel_engine_3ds.elf (runtime multimedia), no a la campaña final. No usarlo tal cual para distribuir el juego. Cuando haya integración, seleccionar el ELF correcto, revisar requisitos de makerom y metadata, crear RSF, icono/banner y configuración de sistema. Asignar title ID propio no conflictivo con aprobación. Verificar SystemMode, compatibilidad Old 3DS, memoria efectiva, permisos de servicios, RomFS/SD y entorno del usuario. Mantener .3dsx para iteración; un CIA no es un requisito para probar Azahar. No asumir que cambiar sólo la extensión crea un CIA.

El repo es público y la licencia no se ha elegido. Mantener atribución clara de proyecto no oficial, no distribuir original, logos ni otros assets propietarios sin permiso. .gitignore ya excluye builds, binarios, .aev, .ogg, .t3x, .shbin, original/, extracted/, sd/, inventarios y DLL/SO. Ampliar cuando se definan formatos de modelos, backups y logs privados. No añadir claves, archivos DSP ni ROMs a Git. El modelo de distribución recomendado anteriormente fue runtime + importador desde copia legítima o permiso explícito para bundle completo, pero no fue confirmado. Contactar con desarrolladores si el propietario lo decide. No asumir permiso por disponibilidad en Internet o por ser demo. No inventar licencia MIT/GPL para el código sin consultar y comprobar compatibilidades de dependencias.
12. Primera tarea para el agente de VS Code
Al recibir este archivo, responder primero con un diagnóstico de la copia local, sin hacer cambios destructivos:
1. Leer AGENTS.md, README.md, docs/V04_VISUAL.md si existe, campaign/main.cpp, include/campaign_scene.hpp, include/campaign.hpp, Makefile, CI y tests.
2. Identificar si se está en v0.3 corregida o v0.4 aplicada. Verificar git status, HEAD, branch, remote y último workflow. Si falta v0.4, pedir el ZIP ya entregado o aplicar solamente tras confirmar la base y conservar cambios locales.
3. Si v0.4 está aplicada: ejecutar tests host si toolchain existe; si no, usar CI. Revisar diff y posible incompatibilidad de APIs. Con autorización, subir al repo y consultar logs del nuevo run. Priorizar arreglar la compilación y confirmar arranque antes de implementar otras features.
4. Pedir captura de las dos pantallas del nuevo binario, FPS, VRAM libre, linear free, región de aplicación. Distinguir renderizado gráfico incorrecto de baja fidelidad estética. No dar por hecho que el preview de PC es idéntico al de Azahar.
5. A continuación, proponer/implementar profiler y fixes de pacing de la sección 9, manteniendo las reglas del usuario. No cambiar mecánicas ni elegir nuevos assets definitivos en esta tarea sin evidencia/confirmación.
Definición de terminado por cambio: código legible y acotado, pruebas actualizadas, compilación host y ARM correcta o estado pendiente explícito, evidencia funcional, impacto sobre RAM/VRAM/FPS, documentación de decisiones y pasos siguientes. Para cada entrega distingue qué se hizo y qué falta. La finalidad última no es un prototipo que sólo recorre seis hitos sintéticos: es el juego completo, fiel, nativo y ejecutable dentro de los límites físicos de una Old 3DS.
