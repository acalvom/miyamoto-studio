# Miyamoto Studio: Dungeon Arena

RPG colaborativo para aprender Git y GitHub con C++17.

## Compilar

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o arena
./arena
```

Usa `./arena --plain` si tu terminal no admite ANSI. En Windows con MinGW, usa `arena.exe`.

## Arquitectura

`Character` y `Enemy` son abstractas. `Warrior`, `Goblin` y `Dragon` implementan métodos virtuales. `Game` posee sus personajes mediante `unique_ptr`. La infraestructura y el menú están preparados; cada tarea modifica un único archivo. Las mecánicas pendientes pueden producir resultados incompletos hasta integrar todas las tareas.

Consulta [las tareas](docs/ISSUES.md) y [el flujo Git](docs/GIT.md). No edites `main.cpp` ni `game.h` durante la hackathon.
