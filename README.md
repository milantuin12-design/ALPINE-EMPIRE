# ALPINE EMPIRE

**Realistic 3D Ski Resort Management Simulator**  
Unreal Engine 5 / C++ / Windows PC

## Repository status

This is the active source repository for ALPINE EMPIRE. The project is being built as a full ski-resort management game, not as a collection of unrelated demos.

The repository currently contains an initial Unreal Engine C++ project foundation and early gameplay-system code. **It is not yet a complete, compiled, or playable game.** The source has not yet been built in Unreal Editor in this environment.

## Implemented source foundation

- Unreal project descriptor, game/editor targets, module and default game mode.
- Shared data types for lift types, piste difficulty/status, weather, and resort asset categories.
- World simulation subsystem with accelerated in-game time, day counter, weather, temperature, wind and snow-depth state.
- Named resort-asset component for player-defined names and operating-cost metadata.
- Lift control component: lift configuration, capacity counters, start/stop, emergency stop/reset, speed adjustment, day/night schedules, night-storage state and wind-limit safety hold.
- Lift-station control-panel actor exposing Blueprint-callable start, stop, emergency stop, reset, speed and night-storage controls.
- Piste actor with spline route, difficulty, evening-skiing settings, accident/maintenance closure and inspection-gated reopening.
- Employee management subsystem with roles, assignment, status and payroll estimate.
- Economy subsystem with balance, income, expenses, visitor count and purchase affordability.
- Visitor needs component for hunger, thirst, energy and resting behaviour.
- Snow-surface component for snow depth, grooming quality, ice and skier wear.
- Accident manager that records incidents and closes pistes for serious/critical accidents.
- Restaurant actor with seats, meal stock, guest needs recovery and sales revenue.

## Important implementation boundaries

The current lift night-storage feature is a **control/state foundation only**. Physical cabin/chair movement from the cable into a garage, rail switches, garage bays and morning reinsertion still need to be built. Lift capacity is currently a logical counter; physical queueing, detachable grips, passenger animation and vehicle circulation are not complete.

The current piste spline is a route data component; realistic terrain-conforming piste meshes, fences, signs and skier physics still need implementation. The visitor component models needs but does not yet spawn or autonomously navigate a crowd. Snow values are gameplay data and are not yet connected to a final snow shader, deformable terrain, tracks or grooming vehicle simulation. Restaurant logic is a gameplay foundation and still needs a finished building, menu UI and queue/pathfinding.

## Next development milestones

1. **Compile and stabilize** — open the project in the target Unreal Engine version, resolve any compiler/API issues and establish a repeatable Windows build.
2. **Real 3D mountain world** — terrain/landscape, alpine peaks, forests, snow materials, lighting, atmosphere, piste geometry and optimization.
3. **Physical lift network** — towers, cable, cabins/chairs, station terminals, boarding/unloading, queue lanes, lift circuit movement and garage storage.
4. **Build and management mode** — place/rotate infrastructure, name every asset, edit capacity, schedules, costs and staff assignments.
5. **Visitors and resort economy** — arrival/spawning, ticketing, pathfinding, skiing, restaurants, satisfaction and financial simulation.
6. **Snow operations and safety** — grooming vehicles, snow cannons, weather effects, patrol/rescue AI, fences, signage and piste inspection.
7. **Presentation and release** — realistic art/audio, full management UI, performance testing, save/load and packaged Windows build.

## Requirements

- Unreal Engine 5.6 (the project association and target include order currently point to 5.6).
- Visual Studio 2022 with the C++ game development workload.
- Windows 10/11.

## Opening the project

Open `ALPINE-EMPIRE.uproject` with Unreal Engine 5.6. Generate Visual Studio project files if prompted, then compile the Editor target. If using another UE5 minor version, update the project association and target include-order setting to match the installed engine.

## Build status

No packaged Windows executable has been produced yet. A successful GitHub commit means the source files were saved to the repository; it does not mean Unreal has compiled or tested them.

## New 3D construction foundation

- Pistes now support spline-generated surface segments using an assignable static mesh and material, adjustable width scale, segment length, and collision.
- Lift infrastructure now has a dedicated actor with a spline cable route, instanced support towers, configurable vehicle mesh/count/scale, and vehicles that circulate while the lift control component reports the lift as running.
- For continuous lift circulation, author the cable spline as a closed loop through both stations. An open spline uses a back-and-forth vehicle motion.
- Mesh assets are intentionally assigned in the Unreal Editor: use a ribbon-like piste mesh whose forward axis is X, a cable mesh whose forward axis is X, plus suitable tower and cabin/chair meshes.

These systems are source-code foundations and still require asset assignment, level setup, Unreal compilation, visual tuning, and in-engine testing. The lift vehicle movement is a visual prototype: it does not yet simulate station boarding, detachable grips, cable physics, or physical night-storage garage transfers.

## Chunked alpine mountain terrain

- Added `AAlpineMountainTerrainActor`, a procedural mountain-range generator using Unreal's ProceduralMeshComponent plugin.
- Default footprint is approximately 9.6 km × 9.6 km, divided into independently generated mesh sections rather than one monolithic terrain section.
- Terrain height combines broad noise, sharper ridgelines, three large alpine massifs, medium-scale variation and fine surface variation.
- Adjustable chunk count, resolution, chunk size, base elevation, mountain relief, ridge sharpness and deterministic seed.
- Optional collision generation and an assignable terrain material. Vertex colors carry a low-to-high elevation mask for snow/rock blending in a material.

The terrain generator creates a stylized procedural alpine landform as a technical foundation. It is not yet a photorealistic authored mountain landscape: rock cliffs, sculpted ski bowls, forest placement, snow materials, erosion detail, piste integration, LODs and performance profiling remain future work. Unreal compilation and in-editor testing have not yet been performed.

## Alpine forest scattering

- Added `AAlpineForestScatterActor`, using instanced static meshes for efficient tree placement.
- Trees are scattered deterministically from a seed over the terrain footprint, with configurable spacing and density.
- Placement samples the mountain height and surface normal, so trees can be limited by elevation bands and maximum slope to create a basic alpine tree line.
- Assign a suitable conifer mesh and the generated terrain actor in the Unreal Editor. Place the forest actor in the level and generate its instances.

This is a procedural forest-placement foundation, not a finished forest art pass. Species variation, clustered tree groups, forest-edge shaping, snow accumulation on branches, wind animation, and piste/building exclusion zones remain to be implemented.


## First playable 3D skiing foundation

The project now includes an initial in-game playtest path:
- A controllable third-person skiing character with camera follow, acceleration, steering, braking and jumping.
- A minimal on-screen control HUD.
- Keyboard/mouse input mappings (W/S, A/D, mouse, Shift and Space).
- The game mode spawns a procedural alpine mountain at runtime, creates a PlayerStart above the terrain, scatters a first pass of conifer-shaped tree instances and adds a directional sun.
- The procedural terrain triangle winding has been corrected so the surface faces upward for collision.

### Start the playtest in Unreal Engine 5.6

1. Open **ALPINE-EMPIRE.uproject** in Unreal Engine 5.6 and allow the C++ modules to compile.
2. Create or open an empty level if the editor asks for one. The game mode generates the first mountain world when Play begins.
3. Press **Play** in the editor viewport.
4. Controls: **W** ski forward, **S** slow/reverse, **A/D** steer, **Shift** brake, **Space** jump, **mouse** look around.

This is an early playable movement/world bootstrap, not the finished resort-management game. It still needs a successful UE 5.6 compile and in-editor testing. The temporary cone tree mesh is only a placeholder; authored snow/rock materials, realistic tree assets, proper pistes, functioning lift boarding, management UI, visitor simulation, and a packaged Windows executable are not yet included. No packaged executable is currently available.

## Browser version (new direction)

The project now also includes a browser-based 3D version in `index.html`. It uses Three.js from a CDN and runs in a modern browser with WebGL; no Unreal Engine or Visual Studio installation is required to try this version. An internet connection is required to load Three.js.

### Try it locally

1. Download the repository ZIP and extract it.
2. Open the extracted folder in a terminal and run a local static server (for example, `python -m http.server 8000`).
3. Open `http://localhost:8000` in Chrome or Edge.

Opening the HTML file directly may be blocked by browser module security, so use a local server.

### Publish it with GitHub Pages

In the repository, open **Settings → Pages**, choose **Deploy from a branch**, select **main** and **/(root)**, then Save. After GitHub Pages finishes publishing, its Pages panel will show the website URL.

The browser version is an early playable 3D foundation, not the finished full simulator. It currently has procedural alpine terrain, trees, pistes, a skier controller, moving lift cabins, and basic build/management controls. Advanced systems such as realistic skier crowds, working boarding/queues, staff AI, terrain sculpting, physical night storage, and full economy simulation still need implementation.
