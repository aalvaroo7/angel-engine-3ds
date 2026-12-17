# Angel Engine / Old 3DS — v0.3 diagnostic campaign (unofficial)

**Objetivo aprobado:** port nativo 3D del videojuego completo de Steam, no demake. Old 3DS, pruebas inicialmente en PC, publicación futura en GitHub. No se dispone de archivos originales. Esta entrega **no es el juego original ni un port fiel completo**: implementa un prototipo jugable de principio a fin por los seis hitos identificados de dos longplays, con datos de prueba explícitos. El núcleo de campaña y escena 3D son compartidos entre PC y un nuevo target 3DS. Los archivos multimedia y sondas de v0.2 se conservan, independientes.

## Probar en Windows

Requisitos: Python 3 x64 con Tcl/Tk, CMake y Visual Studio 2022 Build Tools (carga «Desarrollo para el escritorio con C++»). Extrae el ZIP, abre PowerShell dentro de la carpeta y ejecuta:

```powershell
powershell -ExecutionPolicy Bypass -File .\run_windows.ps1
```

Alternativa manual:

```powershell
cmake -S . -B build-host -G "Visual Studio 17 2022" -A x64
cmake --build build-host --config Release
ctest --test-dir build-host -C Release --output-on-failure
py -3 host/campaign.py build-host/Release/ae_campaign.dll
```

El visor ejecuta C++ nativo y una UI Python/Tk, no es un emulador. No se entrega un ejecutable Windows precompilado; la compilación Windows no se ha probado aquí. La CI incluye la DLL y el script si el job finaliza correctamente. En Linux:

```sh
cmake -S . -B build-host -DCMAKE_BUILD_TYPE=Release
cmake --build build-host -j2
ctest --test-dir build-host --output-on-failure
python3 host/campaign.py build-host/libae_campaign.so
```

### Jugar al prototipo

A abre terminal; cambia código con las flechas y confirma con A. El código de prueba se indica en pantalla. El paciente se muestra en 3D: mueve el brazo con flechas; `*` es herida pendiente, `@` posición del brazo en el panel inferior. X cambia herramienta hasta la indicada. A entra en el puzle. Las instrucciones aparecen en el panel. Gestiona las averías y no dejes agotarse el sueño u oxígeno. Al terminar un paciente, D permite descargar calor y A avanza. B reintenta tras morir; N reinicia toda la campaña; Escape sale. Todos los botones también admiten ratón.

| PC | 3DS (previsto) | Acción |
|---|---|---|
| Flechas | Cruceta | Mover, navegar y resolver |
| A | A | Confirmar |
| B | B | Cancelar/reintentar |
| X | X | Seleccionar herramienta |
| Y | Y | Sedación |
| F | L | Reparar fusible |
| C | R | Calibrar |
| P | Táctil inferior izquierda | Restablecer energía |
| H | Táctil inferior centro | Agua bendita |
| D | Táctil inferior derecha | Disipar calor |
| N | SELECT | Reiniciar |
| Escape | START | Salir |

Los controles, códigos y valores son provisionales, exclusivos del diagnóstico. No representan la asignación final.

## Compilar para Old 3DS / Azahar

Con devkitARM, libctru, Citro3D, Citro2D, picasso y portlibs (ver docs/README_V02.md):

```sh
make -j2 campaign
```

Produce `angel_engine_campaign.3dsx` si compila correctamente. La campaña usa GPU 3D en pantalla superior y consola inferior con tres zonas táctiles. Conserva los otros targets `make all` (vídeo/audio) y `make probe` (sonda 3D). El target de campaña **no** integra aún el runtime de vídeo/audio. No se ha compilado para ARM ni ejecutado en Azahar/Old 3DS. El CIA sigue pendiente; no se han inventado title ID, icono ni metadatos de empaquetado. GitHub Actions intenta compilar los tres targets; no se ha ejecutado en GitHub aquí.

## Diseño e investigación

- `include/campaign.hpp`: tabla de hitos, máquina de estados, perfil Fixture y cinco puzles diagnósticos; estado fijo de 136 bytes medido en Linux x64; sin asignación dinámica en el núcleo.
- `include/campaign_scene.hpp`: escena y brazo de prueba 3D, capacidad acotada a 32 cajas.
- `host/campaign_bridge.cpp`, `host/campaign.py`: interfaz C y visor interactivo.
- `campaign/main.cpp`: backend PICA200 basado en la sonda de v0.2.
- `tests/campaign_test.cpp`: recorrido automatizado, cinco puzles, fallos, recuperación y geometría.
- `docs/WALKTHROUGH_V3.md`: fuentes, marcas de tiempo comparadas, ruta, límites y protocolo de observación.
- `docs/FEATURE_STATUS_V3.csv`: trazabilidad por mecánica. `docs/OBSERVATIONS_TEMPLATE.csv`: plantilla de captura de evidencia.
- `docs/README_V02.md`: instrucciones heredadas para probes y medios; sus afirmaciones de estado corresponden a v0.2.

## Estado y publicación

Se conoce el orden de seis hitos de los longplays, no el número total de rutas/operaciones alternativas del original. No hay activos originales, narrativa íntegra, reglas exactas ni desenlace reproducido. La fase final sólo indica el checkpoint alcanzado. Los 12 pacientes y 74 lesiones de prueba no son datos del original. No se ha asignado licencia ni se ha publicado el proyecto. El ZIP contiene código y geometría propios de prueba y referencias a fuentes públicas, no archivos comerciales. Antes de publicar un port que incorpore recursos originales debe confirmarse el permiso o un mecanismo de importación legítimo y revisar la licencia del código.
