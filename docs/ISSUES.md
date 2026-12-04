# Backlog de Miyamoto Studio: Dungeon Arena

Los códigos DA son identificadores internos; enlaza el número real de GitHub en cada PR.

Consulta el [README](../README.md) para ver las fichas de personajes y los diagramas de dependencias.

## Fase I — Misiones principales

El selector inicial del Guerrero está preparado. DA-11 implementa la rotación de dos enemigos; DA-20 la ampliará.

### DA-01 — Personalizar el titulo

**XP:** 0 (demo docente, fuera de competición)

**Historia:** Como jugador, quiero ver el nombre definitivo del juego.

**Criterios de aceptación:** Cambiar el titulo a Miyamoto Studio: Dungeon Arena.

**Archivo:** `src/title.cpp`

**Rama:** `feat/da-01-title`

**Ronda:** Demo docente

### DA-02 — Ataque base del guerrero

**XP:** 0 (demo docente, fuera de competición)

**Historia:** Como jugador, quiero que mi guerrero tenga fuerza.

**Criterios de aceptación:** Devolver 20 puntos de ataque.

**Archivo:** `include/warrior.h`

**Rama:** `feat/da-02-warrior`

**Ronda:** Inicio

### DA-03 — Ataque del goblin

**XP:** 100

**Historia:** Como jugador, quiero un enemigo capaz de atacar.

**Criterios de aceptación:** Devolver 12 puntos de ataque.

**Archivo:** `include/goblin.h`

**Rama:** `feat/da-03-goblin`

**Ronda:** Inicio

### DA-04 — Barra de salud

**XP:** 200

**Historia:** Como jugador, quiero visualizar mi salud.

**Criterios de aceptación:** Mostrar diez caracteres entre corchetes, con # para vida y . para huecos; redondear hacia abajo y limitar entre cero y diez; si maxHp no es positivo, devolver una barra vacía.

**Archivo:** `src/bar.cpp`

**Rama:** `feat/da-04-bar`

**Ronda:** Inicio

### DA-05 — Combate basico

**XP:** 350

**Historia:** Como jugador, quiero atacar al enemigo.

**Criterios de aceptación:** No atacar si alguien esta derrotado; restar power() del heroe sin vida negativa; actualizar mensaje.

**Archivo:** `src/attack.cpp`

**Rama:** `feat/da-05-attack`

**Ronda:** Hackathon

### DA-06 — Consumir pociones

**XP:** 200

**Historia:** Como jugador, quiero recuperar salud.

**Criterios de aceptación:** Curar 30 sin superar maxHp; gastar una pocion solo si hay vida perdida, pociones y jugador vivo.

**Archivo:** `src/heal.cpp`

**Rama:** `feat/da-06-heal`

**Ronda:** Hackathon

### DA-07 — Defensa del heroe

**XP:** 100

**Historia:** Como jugador, quiero preparar una defensa.

**Criterios de aceptación:** Si esta vivo, activar defending y mostrar mensaje.

**Archivo:** `src/defend.cpp`

**Rama:** `feat/da-07-defend`

**Ronda:** Hackathon

### DA-08 — Contraataque enemigo

**XP:** 500

**Historia:** Como jugador, quiero que el enemigo responda.

**Criterios de aceptación:** Si ambos viven, restar power() del enemigo; reducir a la mitad si defending; consumir defensa; limitar vida a cero; conservar mensaje previo.

**Archivo:** `src/enemy_turn.cpp`

**Rama:** `feat/da-08-enemy-turn`

**Ronda:** Hackathon

### DA-09 — Habilidad especial

**XP:** 350

**Historia:** Como jugador, quiero un golpe poderoso con coste.

**Criterios de aceptación:** Si ambos viven y jugador tiene mas de 10 HP, gastar 10 HP y causar doble power(); limitar vida enemiga a cero.

**Archivo:** `src/special.cpp`

**Rama:** `feat/da-09-special`

**Ronda:** Hackathon

### DA-10 — Recompensas

**XP:** 350

**Historia:** Como jugador, quiero obtener oro al vencer.

**Criterios de aceptación:** Si enemigo derrotado y no recompensado, sumar reward() al oro del héroe, incrementar wins de Game y marcar rewarded.

**Archivo:** `src/loot.cpp`

**Rama:** `feat/da-10-loot`

**Ronda:** Hackathon

### DA-11 — Encuentros polimorficos

**XP:** 500

**Historia:** Como jugador, quiero enfrentar enemigos diferentes.

**Criterios de aceptación:** Solo tras derrotar al enemigo y cobrar recompensa, alternar Goblin/Dragon segun paridad de wins; reiniciar rewarded y defending.

**Archivo:** `src/next_enemy.cpp`

**Rama:** `feat/da-11-next-enemy`

**Ronda:** Hackathon

### DA-12 — Progresion

**XP:** 350

**Historia:** Como jugador, quiero subir de nivel por mis victorias.

**Criterios de aceptación:** Nivel objetivo 1+wins/2 (wins de Game); por nivel ganado aumentar maxHp y hp en 10. No repetir mejora.

**Archivo:** `src/level.cpp`

**Rama:** `feat/da-12-level`

**Ronda:** Hackathon

### DA-13 — Fuerza del dragon

**XP:** 100

**Historia:** Como jugador, quiero un dragon mas peligroso.

**Criterios de aceptación:** Devolver 24 puntos de ataque.

**Archivo:** `include/dragon.h`

**Rama:** `feat/da-13-dragon`

**Ronda:** Cierre

### DA-14 — Inventario visible

**XP:** 100

**Historia:** Como jugador, quiero consultar mis recursos.

**Criterios de aceptación:** Mostrar oro y pociones en message.

**Archivo:** `src/inventory.cpp`

**Rama:** `feat/da-14-inventory`

**Ronda:** Cierre

### DA-15 — Estadisticas visibles

**XP:** 100

**Historia:** Como jugador, quiero consultar mi progreso.

**Criterios de aceptación:** Mostrar victorias y nivel en message.

**Archivo:** `src/statistics.cpp`

**Rama:** `feat/da-15-statistics`

**Ronda:** Cierre

## Fase II - Nuevos enemigos y héroes

Solo después de la ronda principal. Las clases nuevas se integran primero; su selección jugable llega en DA-20/21.

### DA-16 — Añadir Esqueleto

**Historia:** Como jugador, quiero disponer del personaje Esqueleto.

**Criterios de aceptación:** Crear Skeleton derivada de Enemy; name() devuelve Esqueleto, power() devuelve 9, vida 45, reward() devuelve 15. No modificar game.h ni main.cpp. La integración jugable se realiza en otra misión.

**Archivo:** `include/skeleton.h`

**Rama:** `feat/da-16-skeleton`

**Ronda:** Ampliación

**XP:** 200

### DA-17 — Añadir Orco

**Historia:** Como jugador, quiero disponer del personaje Orco.

**Criterios de aceptación:** Crear Orc derivada de Enemy; name() devuelve Orco, power() devuelve 18, vida 80, reward() devuelve 40. No modificar game.h ni main.cpp. La integración jugable se realiza en otra misión.

**Archivo:** `include/orc.h`

**Rama:** `feat/da-17-orc`

**Ronda:** Ampliación

**XP:** 200

### DA-18 — Añadir Mago

**Historia:** Como jugador, quiero disponer del personaje Mago.

**Criterios de aceptación:** Crear Mage derivada de Hero; name() devuelve Mago, power() devuelve 28. No modificar game.h ni main.cpp. La integración jugable se realiza en otra misión.

**Archivo:** `include/mage.h`

**Rama:** `feat/da-18-mage`

**Ronda:** Ampliación

**XP:** 200

### DA-19 — Añadir Arquero

**Historia:** Como jugador, quiero disponer del personaje Arquero.

**Criterios de aceptación:** Crear Archer derivada de Hero; name() devuelve Arquero, power() devuelve 24. No modificar game.h ni main.cpp. La integración jugable se realiza en otra misión.

**Archivo:** `include/archer.h`

**Rama:** `feat/da-19-archer`

**Ronda:** Ampliación

**XP:** 200

### DA-20 — Ampliar encuentros

**Historia:** Como jugador, quiero enfrentar cuatro tipos de enemigos.

**Criterios de aceptación:** Tras DA-11, DA-16 y DA-17, rotar Goblin, Dragon, Esqueleto, Orco según wins % 4. Conservar guardas y reinicios. No cambiar main.cpp.

**Archivo:** `src/next_enemy.cpp`

**Rama:** `feat/da-20-roster`

**Ronda:** Ampliación

**XP:** 350

### DA-21 — Seleccionar héroe

**Historia:** Como jugador, quiero elegir Guerrero, Mago o Arquero.

**Criterios de aceptación:** Tras DA-18 y DA-19, ampliar el selector inicial existente (1. Guerrero) a 1, 2 o 3; por defecto Guerrero; conservar el estado dentro de Hero y usar unique_ptr<Hero>. La interfaz ya selecciona el dibujo automáticamente.

**Archivo:** `src/main.cpp`

**Rama:** `feat/da-21-hero-select`

**Ronda:** Ampliación

**XP:** 350

### DA-22 — Manual del jugador

**Historia:** Como jugador, quiero consultar las acciones.

**Criterios de aceptación:** Crear tabla de las ocho opciones 0–7 y explicar coste del especial, defensa, pociones y encuentros. No modificar código.

**Archivo:** `docs/CONTROLES.md`

**Rama:** `docs/da-22-controls`

**Ronda:** Ampliación

**XP:** 100
