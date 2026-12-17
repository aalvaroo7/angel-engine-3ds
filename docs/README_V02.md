# Angel Engine / Old 3DS — base técnica 0.2 (no oficial)

**Objetivo aprobado:** reimplementación nativa del videojuego completo de Steam (AppID 4173750), conservando el entorno 3D y las mecánicas; no demake 2D ni 2.5D. Old 3DS como plataforma objetivo, pruebas iniciales en ordenador, futura distribución en GitHub. No se dispone de los recursos originales.

**Estado:** dos sondas técnicas, no juego completo. La escena 3D es sintética y no reproduce la sala original. Se mantienen los requisitos multimedia y de doble pantalla del pliego. El objetivo CIA sigue vigente; no se ha compilado para ARM ni generado un CIA funcional en este entorno.

## Novedades de 0.2

- `include/probe.hpp`: geometría 3D en coordenadas reales, cámara, brazo de prueba y entrada abstracta. 15 cajas / 180 triángulos; no son modelos originales.
- `probe/`: backend Citro3D PICA200 con shader de proyección perspectiva, VBO lineal y depth test; ejecutable independiente para aislar fallos gráficos del runtime multimedia. La pantalla inferior es consola de diagnóstico, no UI definitiva.
- `host/`: rasterizador de referencia C++20 con z-buffer, clipping de near plane y visor Tk en PC; usa el mismo código de escena y movimiento. No es emulación de la PICA200 ni prueba de rendimiento ARM.
- `CMakeLists.txt` y `tests/probe_test.cpp`: compilación y pruebas de escritorio.
- `.github/workflows/build.yml`: CI propuesta para Linux, Windows y devkitARM. No ejecutada en GitHub todavía.
- `docs/EVIDENCE.csv`: matriz de mecánicas documentadas y elementos sin verificar; no se inventan reglas originales.

## Inicio rápido: PC Windows

### Opción A: compilación local del visor nativo de referencia

Instala Python 3 con Tk (instalador oficial de Python, opción Tcl/Tk), CMake y Visual Studio 2022 Build Tools con la carga de trabajo Desarrollo para el escritorio con C++. Abre PowerShell en la carpeta del proyecto:

```powershell
cmake -S . -B build-host -G "Visual Studio 17 2022" -A x64
cmake --build build-host --config Release
ctest --test-dir build-host -C Release --output-on-failure
py -3 host/viewer.py build-host/Release/ae_host.dll
```

Utiliza Python x64 para cargar la DLL x64. Flechas izquierda/derecha: cámara; Q/E: desplazamiento horizontal de brazo; flechas arriba/abajo: altura; B: reiniciar; Escape: salir. Son controles de prueba, no una adaptación definitiva del juego.

### Opción B: GitHub Actions y Azahar

1. Crea un repositorio propio (privado mientras se confirma la licencia). Sube el código del ZIP conservando `.github/` y `.gitignore`.
2. En Actions, ejecuta `Validate and build probes` y abre el resultado. Si el job `arm` termina correctamente, descarga el artefacto `3ds-probes`. Si termina con error, conserva el log; no se da por hecho que la compilación vaya a funcionar.
3. Instala Azahar desde https://azahar-emu.org/pages/download/ y abre `angel_engine_3d_probe.3dsx` mediante el menú de apertura de archivos. Configura los controles del emulador y, si está disponible, desactiva el modo New 3DS. START cierra la sonda. D-pad: cámara y altura del brazo; L/R: desplazamiento horizontal; B: reset. El contador de FPS es diagnóstico, no una certificación de rendimiento real.
4. `angel_engine_3ds.3dsx` es la sonda de medios anterior; para ejecutarla con vídeo/audio añade los medios de prueba generados a la SD virtual del emulador (abre la carpeta de usuario de Azahar y localiza su `sdmc`).

Para el visor Windows sin compilador local, el job `host` de Windows genera el artefacto `host-windows-latest` si la compilación y pruebas pasan. Tras descomprimirlo, usa `py -3 host/viewer.py build-host/Release/ae_host.dll` desde la carpeta que contiene ambas subcarpetas. Python sigue siendo necesario.

### Linux / WSL (pruebas y visor con entorno gráfico)

```sh
cmake -S . -B build-host -DCMAKE_BUILD_TYPE=Release
cmake --build build-host -j2
ctest --test-dir build-host --output-on-failure
python3 host/viewer.py build-host/libae_host.so
```

En Linux instala `python3-tk` si no está disponible. WSL requiere acceso gráfico para abrir el visor. Los tests no necesitan pantalla.

### Compilar ambas sondas para 3DS localmente

Con devkitARM, libctru, Citro2D, Citro3D, Tremor, picasso y Python instalados (véase la sección de requisitos del SDK más abajo):

```sh
make -j2 all probe
```

No se ha verificado este comando con el SDK en esta entrega. No hay un port ARM compilado incluido.

## Recursos y publicación

No se distribuyen assets, diálogos, DLL, ejecutables comerciales, firmware de Nintendo ni claves. Los archivos extraídos permanecen fuera del repositorio. La demo oficial gratuita (AppID 4374740) puede servir como referencia de investigación **si se aprueba**, no sustituye al juego completo. Para alcanzar fidelidad visual y narrativa hacen falta una copia autorizada del juego completo o recursos/especificaciones facilitados por los titulares. No se ha asignado una licencia al código ni se ha publicado el repositorio: confirmar ambas cuestiones con el propietario del proyecto. La geometría sintética y asignaciones de prueba son reversibles, no decisiones definitivas de diseño.

## Documentación heredada de 0.1: runtime multimedia

## Contenido

- `include/core.hpp`: máquina de estados estática y lector AEV1 acotado, independiente del SDK.
- `source/main.cpp`: dos pantallas, input físico/táctil y reproducción de ETC1 con scanlines; pantalla inferior de diagnóstico, no terminal del juego.
- `include/audio.hpp`: decodificación incremental Vorbis mono y tres buffers NDSP.
- `tools/pack_video.py`: conversión FFmpeg + tex3ds a AEV1; no requiere decodificación JPEG/H.264 en la consola.
- `tools/inventory_unity.py`, `tools/export_unity.py`: inventario y exportación local de tipos Unity compatibles; los fallos quedan anotados.
- `docs/RESEARCH.md`: fuentes, evidencia y árbol provisional de operaciones; `docs/ARCHITECTURE.md`: límites y decisiones pendientes.
- `tests/core_test.cpp`: pruebas nativas en PC.

## 1. Pruebas PC (Linux/WSL)

```sh
g++ -std=c++20 -Wall -Wextra -Werror -fno-exceptions -fno-rtti -Iinclude tests/core_test.cpp -o /tmp/ae_core_test
/tmp/ae_core_test
python3 -m py_compile tools/*.py
```

Resultado obtenido: PASS para FSM, temporización, lectura aleatoria y rechazo de archivos inválidos/ausentes. No es una prueba de GPU, DSP ni hardware real.

## 2. Entorno 3DS

Instalar devkitPro siguiendo https://devkitpro.org/wiki/Getting_Started. En su shell (o Linux con pacman de devkitPro):

```sh
dkp-pacman -S 3ds-dev 3ds-libvorbisidec 3ds-libogg
# Linux con instalación estándar, si no está cargado el entorno:
source /etc/profile.d/devkit-env.sh
make
```

Comprueba `arm-none-eabi-g++ --version`, `tex3ds --help` y que `DEVKITARM` esté definido. En Windows usa la shell MSYS2 instalada por devkitPro; los comandos de entorno pueden diferir. El Makefile está preparado pero no ha sido ejecutado con el SDK en esta entrega.

## 3. Generar medios de prueba propios

```sh
mkdir -p sd/3ds/angel_engine_3ds
ffmpeg -f lavfi -i testsrc2=size=400x240:rate=15 -t 5 -c:v mpeg4 test.mp4
python3 tools/pack_video.py test.mp4 sd/3ds/angel_engine_3ds/test.aev --fps 15
ffmpeg -f lavfi -i sine=frequency=440:sample_rate=22050 -t 5 -ac 1 -c:a libvorbis -q:a 2 sd/3ds/angel_engine_3ds/test.ogg
```

Copiar el contenido de `sd/` a la raíz de la SD. Copiar `angel_engine_3ds.3dsx` a `/3ds/angel_engine_3ds/`. Ejecutar desde Homebrew Launcher. A o botón táctil izquierdo: reproducir/pausar; B o derecho: reiniciar; START: salir. Si falta `test.ogg`, se ejecuta sin audio. Si falta `test.aev`, muestra un error. En consolas que lo requieran, NDSP necesita un DSP dump propio en `sdmc:/3ds/dspfirm.cdc`.

## 4. Recursos originales (solo a partir de tu copia autorizada)

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install UnityPy
python tools/inventory_unity.py '/ruta/Angel Engine_Data' inventory.csv
python tools/export_unity.py '/ruta/Angel Engine_Data' extracted
```

El inventario determina si existen VideoClip, TextAsset, Shader, Mesh, etc. Los nombres exactos y formatos dependen del build. Para VideoClip y recursos externos `.resS`/`.resource`, abrir la carpeta completa del juego en AssetRipper (https://github.com/AssetRipper/AssetRipper/releases), revisar las referencias y exportar el contenido primario; no se presupone que los vídeos puedan extraerse directamente ni que sean MP4. Si hay `StreamingAssets`, comprobar sus formatos mediante `ffprobe`. El runtime no carga shaders Unity; los efectos CRT se reimplementan. GDRE Tools no corresponde al build Unity identificado.

Ejemplos de conversión de un archivo autorizado ya extraído:

```sh
python tools/pack_video.py clip.mp4 sd/3ds/angel_engine_3ds/test.aev --fps 15
ffmpeg -i voice.wav -ac 1 -ar 22050 -c:a libvorbis -q:a 2 sd/3ds/angel_engine_3ds/test.ogg
tex3ds -f etc1 -q medium -o still.t3x still.png
```

El último comando prepara un recurso estático para futura integración; la base actual solo reproduce AEV1. Si se usa 3D original, exportar meshes/materiales/animaciones y evaluar reducción de geometría, texturas y lógica antes de implementar. Los medios del juego no deben redistribuirse sin autorización.

## 5. CIA

El target `cia` se deja parametrizado: requiere un RSF válido, Title ID no conflictivo, icono SMDH y banner propios. Una vez aprobada y verificada la configuración, y con makerom instalado:

```sh
make cia RSF=/ruta/app.rsf ICON=/ruta/icon.smdh BANNER=/ruta/banner.bnr
```

No se ha generado un CIA ficticio ni se ha asignado un ID arbitrario. La selección de modo de memoria y permisos debe probarse con la consola/CFW concretos. Los permisos de FS, DSP, GPU y APT deben estar disponibles. Verificar el exheader antes de instalar.
