# ⚔️ Miyamoto Studio: Dungeon Arena

> UDIT · Aula Miyamoto · Taller de Git, GitHub y C++

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C) ![Git](https://img.shields.io/badge/Git-control%20de%20versiones-F05032) ![POO](https://img.shields.io/badge/POO-polimorfismo-7950b8)

## 🏰 Nuestra misión

Somos un estudio de videojuegos y tenemos un prototipo de RPG por turnos. El objetivo es convertirlo en un juego funcional mediante las aportaciones de toda la clase. Cada equipo desarrolla una o varias historias de usuario en su propia rama y propone su integración mediante una Pull Request.

El prototipo compila desde el principio, pero las mecánicas pendientes se activarán al integrar las tareas.

## 🚀 Cómo empezar

Clona el repositorio desde GitHub (botón **Code**) y entra en su carpeta.

### Compilar con GCC / g++

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o arena
```

### Compilar con Clang / clang++

```bash
clang++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o arena
```

### Jugar

```bash
./arena
```

Si tu terminal no admite colores ANSI, usa `./arena --plain`. En Windows con MinGW, ejecuta `arena.exe`.

## 🎮 Controles

| Tecla | Acción             |
| ----- | ------------------ |
| 1     | Atacar             |
| 2     | Defender           |
| 3     | Usar poción        |
| 4     | Habilidad especial |
| 5     | Inventario         |
| 6     | Estadísticas       |
| 7     | Buscar enemigo     |
| 0     | Salir              |

## 🧩 Arquitectura

```mermaid
classDiagram
Character <|-- Warrior
Character <|-- Enemy
Enemy <|-- Goblin
Enemy <|-- Dragon
Game *-- Character : hero
Game *-- Enemy : enemy
class Character {
  <<abstract>>
  +name()
  +power()
}
class Enemy {
  <<abstract>>
  +reward()
}
```

Las clases abstractas `Character` y `Enemy` permiten trabajar con distintos tipos de personajes mediante polimorfismo. `Game` gestiona su propiedad mediante `std::unique_ptr`. La gestión de memoria está preparada.

## 📂 Organización

```text
include/game.h       Declaraciones y modelo
src/main.cpp         Bucle del juego e interfaz
src/*.cpp            Mecánicas asignadas a las tareas
docs/ISSUES.md       Backlog y criterios de aceptación
docs/GIT.md          Guía de trabajo
.github/workflows/   Compilación automática
```

## 🌿 Cómo contribuir

1. Elige una Issue y asígnatela en el tablero.
2. Actualiza `main` y crea la rama indicada en la tarea.
3. Implementa únicamente los cambios asignados y compila.
4. Haz commit y publica tu rama.
5. Abre una Pull Request hacia `main`, enlazando la Issue con `Closes #N`.
6. Espera la revisión e integración. Después actualiza tu `main`.

```bash
git switch main
git pull --ff-only origin main
git switch -c feat/da-02-warrior
# Implementar y comprobar la tarea
git add src/warrior.cpp
git commit -m "feat: implement warrior power"
git push -u origin feat/da-02-warrior
```

No se trabaja directamente sobre `main`. No modifiques `main.cpp` ni `game.h` durante la hackathon. Si necesitas cambios fuera de tu tarea, coméntalo con el profesor.

## 📚 Material de trabajo

- [Historias de usuario](docs/ISSUES.md)
- [Guía de Git](docs/GIT.md)
- [Teoría de Git y GitHub](docs/TEORIA-GIT.md)

**La victoria no consiste en terminar antes que los demás, sino en conseguir que el juego funcione con las aportaciones de todos.**
