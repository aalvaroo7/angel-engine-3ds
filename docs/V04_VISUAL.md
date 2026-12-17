# Validación local de la v0.4.1 · 17/12/2026

El ZIP visual de seis archivos se aplicó sobre la v0.3 corregida. Los tests originales de Windows pasaron 3/3 antes y después del parche. Conviene recompilar desde cero porque las fechas del ZIP pueden hacer que MSBuild reutilice objetos anteriores.

## Reproducción

```sh
cmake -S . -B build-host -DCMAKE_BUILD_TYPE=Release
cmake --build build-host --config Release --clean-first
ctest --test-dir build-host -C Release --output-on-failure
# En el entorno devkitARM
make -j2 all probe campaign
arm-none-eabi-size *.elf
```

Pasaron 5/5 con MSVC 19.44 y GCC 12.2. También pasaron los cinco ejecutables en gcc:15.2.0 con -O3 -std=c++20 -Wall -Wextra -Werror -fno-rtti -fno-exceptions -UNDEBUG -Iinclude -Ihost. Esto reproduce el compilador del fallo de Ubuntu. La nueva revisión local aún no tiene ejecución remota.

Los tres binarios ARM se generaron con devkitpro/devkitarm@sha256:116afba8df8453961de2936ffab20dd441edf4d682856c1ec8b0e53d7ed0bbf5, devkitARM r68, libctru 2.7.0, Citro3D 1.7.1 y Citro2D 1.7.0. SHA-256 de angel_engine_campaign.3dsx de la raíz, e3ed9cac9f86c8d45703444de411d8cbf0d1fd4f701bf9cb6e8c006d4e83d675.

## Medición y límites

- Capturas anteriores al ajuste de inicialización de main. Capturas locales de Azahar en build-host/azahar-v04-surgery.png y build-host/azahar-v041-intro.png. En el arranque de la revisión actual se leen 29,9 FPS, 864 triángulos, 4,8 MiB libres de VRAM, 29,9 MiB libres de RAM lineal y región de aplicación de 96 MiB. Son lecturas puntuales en emulación. La región no indica el consumo del proceso.
- El ELF de campaña pasa de 214232 a 25452 bytes de BSS. El nuevo text ocupa 180312 bytes y data 7532. Se elimina el espejo de 193536 bytes de vértices. Queda una Mesh lineal con metadatos y alineación. Las siete estadísticas ocupan 4312 bytes y la tabla de óvalos 440. La prueba de 73728 escenas alcanza 2064 de 2304 triángulos. La capacidad del diagnóstico independiente probe también creció con el ZIP.
- Los targets suman nominalmente 1228800 bytes de VRAM. Arriba RGBA8 y D24S8, abajo RGBA8 y [D16 de Citro2D](https://github.com/devkitPro/citro2d/blob/v1.7.0/source/base.c#L256-L282). El VBO se escribe después de esperar la cola y [FrameEnd(0)](https://github.com/devkitPro/citro3d/blob/v1.7.1/source/renderqueue.c#L187-L244) limpia la memoria lineal.
- Salir con START para añadir filas a sdmc:/3ds/angel_engine_3ds/profile-v041.csv. Detener el emulador a la fuerza puede impedir la escritura. Un fallo de guardado devuelve 4. El CSV se probó en host. Falta comprobar la salida en SD. Cada fase incluye intervalos completos entre FrameBegin, medias en microsegundos, percentiles por límite superior de 1 ms hasta 128 ms, máximo, sincronizaciones omitidas, uso máximo del buffer de comandos en milésimas y bytes de vértices escritos. Los tiempos internos de Citro3D se solapan con otros tiempos. No sumarlos ni interpretarlos como porcentajes de CPU/GPU.
- Los mínimos de cada pool corresponden a muestras de sesión al inicio, aproximadamente cada segundo y al salir. No captan todos los picos ni la fragmentación. Heap vivo, audio y vídeo quedan NA. Pendientes pruebas de suspensión, estrés prolongado y rendimiento de Old 3DS física.

## Notas históricas del ZIP v0.4 antes de la revisión

# v0.4 visual diagnostic update

Scope: campaign target only. The original game's assets, narrative and rules are still absent. The clinical room, patient and HUD are procedural fixtures, not a verified reconstruction. Controls and diagnostic campaign logic are unchanged.

- Native top resolution 400x240; native bottom resolution 320x240. Target 30 FPS through Citro3D's `C3D_FrameRate(30.f)` and `C3D_FRAME_SYNCDRAW`; display measures submitted frames per second, not emulator speed.
- Faceted patient, metal treatment station, monitors, wall panels, lights and treatment reticle. Static-capacity vertex arrays; VBO refreshed only when visual state changes. No textures or external assets added.
- Bottom screen uses Citro2D shapes and the system font: status meters, treatment grid, puzzle widgets, three touchscreen actions and diagnostics. Same button mapping as v0.3.
- Memory diagnostics: `vramSpaceFree()` and `linearSpaceFree()` are allocator free space; `osGetMemRegionSize(MEMREGION_APPLICATION)` is the application memory-region size, NOT process live RAM. These are not a complete profiler or proof of budget compliance.
- Shared mesh capacity 6,912 vertices (2,304 triangles). Static vertex array 193,536 bytes, handheld VBO 193,536 bytes; approximately 378 KiB together (plus small metadata). Host enumeration of all 512 wound masks and nine cursor positions measured maximum 2,064 triangles. Color/depth render targets for both screens, if RGBA8 and D24S8, have nominal pixel payload 1,382,400 bytes (~1.32 MiB); this is not total VRAM, excludes allocator padding and other allocations. Added HUD also needs its own buffers/system font.
- Host CMake Release tests: 3/3 passed. Native ARM compilation and rendering in Azahar/Old 3DS are not verified for this update. Do not equate 30 FPS in emulation with real console performance. No CIA generated.

References for the new APIs:
- https://github.com/devkitPro/citro3d/blob/master/include/c3d/renderqueue.h
- https://github.com/devkitPro/citro2d/blob/master/include/c2d/base.h
- https://github.com/devkitPro/libctru/blob/master/libctru/include/3ds/os.h
