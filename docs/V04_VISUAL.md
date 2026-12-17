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
