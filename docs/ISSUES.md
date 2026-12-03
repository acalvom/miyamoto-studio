# Backlog de Miyamoto Studio: Dungeon Arena

Los códigos DA son identificadores internos; enlaza el número real de GitHub en cada PR.

## DA-01 — Personalizar el titulo

**Historia:** Como jugador, quiero ver el nombre definitivo del juego.

**Criterios de aceptación:** Cambiar el titulo a Miyamoto Studio: Dungeon Arena.

**Archivo:** `src/title.cpp`

**Rama:** `feat/da-01-title`

**Ronda:** Demo docente

## DA-02 — Ataque base del guerrero

**Historia:** Como jugador, quiero que mi guerrero tenga fuerza.

**Criterios de aceptación:** Devolver 20 puntos de ataque.

**Archivo:** `src/warrior.cpp`

**Rama:** `feat/da-02-warrior`

**Ronda:** Inicio

## DA-03 — Ataque del goblin

**Historia:** Como jugador, quiero un enemigo capaz de atacar.

**Criterios de aceptación:** Devolver 12 puntos de ataque.

**Archivo:** `src/goblin.cpp`

**Rama:** `feat/da-03-goblin`

**Ronda:** Inicio

## DA-04 — Barra de salud

**Historia:** Como jugador, quiero visualizar mi salud.

**Criterios de aceptación:** Mostrar diez caracteres entre corchetes; limitar el valor entre cero y diez.

**Archivo:** `src/bar.cpp`

**Rama:** `feat/da-04-bar`

**Ronda:** Inicio

## DA-05 — Combate basico

**Historia:** Como jugador, quiero atacar al enemigo.

**Criterios de aceptación:** No atacar si alguien esta derrotado; restar power() del heroe sin vida negativa; actualizar mensaje.

**Archivo:** `src/attack.cpp`

**Rama:** `feat/da-05-attack`

**Ronda:** Hackathon

## DA-06 — Consumir pociones

**Historia:** Como jugador, quiero recuperar salud.

**Criterios de aceptación:** Curar 30 sin superar maxHp; gastar una pocion solo si hay vida perdida, pociones y jugador vivo.

**Archivo:** `src/heal.cpp`

**Rama:** `feat/da-06-heal`

**Ronda:** Hackathon

## DA-07 — Defensa del heroe

**Historia:** Como jugador, quiero preparar una defensa.

**Criterios de aceptación:** Si esta vivo, activar defending y mostrar mensaje.

**Archivo:** `src/defend.cpp`

**Rama:** `feat/da-07-defend`

**Ronda:** Hackathon

## DA-08 — Contraataque enemigo

**Historia:** Como jugador, quiero que el enemigo responda.

**Criterios de aceptación:** Si ambos viven, restar power() del enemigo; reducir a la mitad si defending; consumir defensa; limitar vida a cero; conservar mensaje previo.

**Archivo:** `src/enemy_turn.cpp`

**Rama:** `feat/da-08-enemy-turn`

**Ronda:** Hackathon

## DA-09 — Habilidad especial

**Historia:** Como jugador, quiero un golpe poderoso con coste.

**Criterios de aceptación:** Si ambos viven y jugador tiene mas de 10 HP, gastar 10 HP y causar doble power(); limitar vida enemiga a cero.

**Archivo:** `src/special.cpp`

**Rama:** `feat/da-09-special`

**Ronda:** Hackathon

## DA-10 — Recompensas

**Historia:** Como jugador, quiero obtener oro al vencer.

**Criterios de aceptación:** Si enemigo derrotado y no recompensado, sumar reward(), una victoria y marcar rewarded.

**Archivo:** `src/loot.cpp`

**Rama:** `feat/da-10-loot`

**Ronda:** Hackathon

## DA-11 — Encuentros polimorficos

**Historia:** Como jugador, quiero enfrentar enemigos diferentes.

**Criterios de aceptación:** Solo tras derrotar al enemigo y cobrar recompensa, alternar Goblin/Dragon segun paridad de wins; reiniciar rewarded y defending.

**Archivo:** `src/next_enemy.cpp`

**Rama:** `feat/da-11-next-enemy`

**Ronda:** Hackathon

## DA-12 — Progresion

**Historia:** Como jugador, quiero subir de nivel por mis victorias.

**Criterios de aceptación:** Nivel objetivo 1+wins/2; por nivel ganado aumentar maxHp y hp en 10. No repetir mejora.

**Archivo:** `src/level.cpp`

**Rama:** `feat/da-12-level`

**Ronda:** Hackathon

## DA-13 — Fuerza del dragon

**Historia:** Como jugador, quiero un dragon mas peligroso.

**Criterios de aceptación:** Devolver 24 puntos de ataque.

**Archivo:** `src/dragon.cpp`

**Rama:** `feat/da-13-dragon`

**Ronda:** Cierre

## DA-14 — Inventario visible

**Historia:** Como jugador, quiero consultar mis recursos.

**Criterios de aceptación:** Mostrar oro y pociones en message.

**Archivo:** `src/inventory.cpp`

**Rama:** `feat/da-14-inventory`

**Ronda:** Cierre

## DA-15 — Estadisticas visibles

**Historia:** Como jugador, quiero consultar mi progreso.

**Criterios de aceptación:** Mostrar victorias y nivel en message.

**Archivo:** `src/statistics.cpp`

**Rama:** `feat/da-15-statistics`

**Ronda:** Cierre
