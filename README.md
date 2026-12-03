# ⚔️ Miyamoto Studio: Dungeon Arena

![Logotipo de Miyamoto Studio](docs/assets/logo.svg)

> Taller de Git, GitHub y C++

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C) ![Git](https://img.shields.io/badge/Git-control%20de%20versiones-F05032) ![POO](https://img.shields.io/badge/POO-polimorfismo-7950b8)

## 🏰 Nuestra misión

Somos un estudio de videojuegos y tenemos un prototipo de RPG por turnos. El objetivo es convertirlo en un juego funcional mediante las aportaciones de toda la clase. Cada equipo desarrolla una o varias historias de usuario en su propia rama y propone su integración mediante una Pull Request.

El prototipo compila desde el principio, pero las mecánicas pendientes se activarán al integrar las tareas.

## 🗡️ Fase I — Dungeon Arena (DA-01 a DA-15)

**Objetivo principal:** completar un RPG funcional.

- Al arrancar, pulsa `1` para seleccionar Guerrero.
- Tras cada victoria y cobro del botín, la opción `7` alternará Goblin y Dragón cuando DA-11 esté integrada.
- El combate, defensa, pociones, especial, inventario y progresión se completan en esta fase.

![Guerrero, Goblin y Dragón](docs/assets/personajes-principales.svg)

### Arquitectura básica

```mermaid
classDiagram
Character <|-- Warrior
Character <|-- Enemy
Enemy <|-- Goblin
Enemy <|-- Dragon
Game *-- Character : hero
Game *-- Enemy : enemy
Game *-- Stats : player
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

- `Character` y `Enemy` son abstractas.
- `Game` posee los personajes mediante `std::unique_ptr`.
- La vida del héroe está en `Stats`.
- El botín (_loot_) es la recompensa en oro tras vencer.

### Dependencias funcionales

```mermaid
flowchart TD
  A[DA-02 Fuerza héroe] --> B[DA-05 Ataque]
  A --> C[DA-09 Especial]
  D[DA-03 Fuerza goblin] --> E[DA-08 Contraataque]
  F[DA-07 Defensa] --> E
  K[DA-13 Fuerza dragón] --> E
  E --> G[DA-06 Pociones]
  B --> H[DA-10 Botín]
  C --> H
  H --> I[DA-11 Encuentros]
  H --> J[DA-12 Progresión]
  I --> J
```

Las flechas indican dependencias para probar, no necesariamente para programar. Se puede vencer con ataque o especial.

## 🔓 Fase II — Ampliaciones (DA-16 a DA-22)

- Solo se desbloquea tras terminar el juego básico.
- Las cuatro clases nuevas se desarrollan en paralelo.
- DA-20 incorpora Esqueleto y Orco a la rotación (Goblin → Dragón → Esqueleto → Orco)
- DA-21 amplía el selector inicial a Guerrero, Mago y Arquero.
- El héroe no cambia durante la partida.
- DA-22 documenta los controles.

![Esqueleto, Orco, Mago y Arquero](docs/assets/personajes-ampliacion.svg)

### Arquitectura ampliada

```mermaid
classDiagram
Character <|-- Warrior
Character <|-- Mage
Character <|-- Archer
Character <|-- Enemy
Enemy <|-- Goblin
Enemy <|-- Dragon
Enemy <|-- Skeleton
Enemy <|-- Orc
Game *-- Character : hero
Game *-- Enemy : enemy
Game *-- Stats : player
class Character {
  <<abstract>>
  +name()
  +power()
}
class Enemy {
  <<abstract>>
  +hp
  +maxHp
  +reward()
}
```

### Dependencias de integración

```mermaid
flowchart TD
  A[DA-16 Esqueleto] --> E[DA-20 Encuentros ampliados]
  B[DA-17 Orco] --> E
  F[DA-11 Encuentros originales] --> E
  C[DA-18 Mago] --> G[DA-21 Selección de héroe]
  D[DA-19 Arquero] --> G
  H[DA-22 Manual del jugador]
```

- DA-20 comienza después de DA-11, DA-16 y DA-17;
- DA-17 modifica `next_enemy.cpp`.
- DA-21 comienza después de DA-18 y DA-19; modifica `main.cpp`.

Las ilustraciones representan los objetivos de cada fase; el juego usa dibujos ASCII genéricos.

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

Al arrancar, selecciona `1` para Guerrero; las opciones `2` y `3` del selector se habilitan con DA-21. Después se muestra el menú de combate.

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

1. Elige una Issue y asígnatela en el tablero del proyecto [Miyamoto Studio](https://github.com/users/acalvom/projects/4/views/1).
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

- No se trabaja directamente sobre `main`.
- No modifiques `main.cpp` ni `game.h` durante las misiones principales.
- DA-21 permite modificar `main.cpp` expresamente.
- Si necesitas cambios fuera de tu tarea, coméntalo con el profesor.

## 🏆 Misiones y XP

Consulta las puntuaciones de [ISSUES.md](docs/ISSUES.md). Solo se suman al fusionar una PR válida; DA-01 y DA-02 son demos sin puntos. Las ampliaciones se desbloquean tras completar la fase I.

## 📚 Material de trabajo

- [Historias de usuario](docs/ISSUES.md)
- [Guía de Git](docs/GIT.md)
- [Teoría de Git y GitHub](docs/TEORIA-GIT.md)

**La victoria no consiste en terminar antes que los demás, sino en conseguir que el juego funcione con las aportaciones de todos.**
