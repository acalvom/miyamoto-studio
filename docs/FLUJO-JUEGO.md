# ⚔️ Miyamoto Studio: Dungeon Arena

## 1. Idea general del videojuego

Este documento describe el comportamiento objetivo una vez completadas las misiones.

Dungeon Arena es un RPG de combate por turnos en terminal. El objetivo es sobrevivir a tantos encuentros como sea posible, derrotando enemigos y acumulando oro, victorias y niveles.

- **Fase I:** el jugador controla al Guerrero y se enfrenta alternativamente al Goblin y al Dragón.
- **Fase II (ampliaciones):** puede elegir también al Mago o al Arquero; la rotación de enemigos incorpora al Esqueleto y al Orco.

El héroe comienza con 100 puntos de vida, 3 pociones, 0 monedas y nivel 1. Las pociones son limitadas: no se obtienen más al derrotar enemigos. El oro se acumula, pero no existe una tienda en esta versión.

Cada acción devuelve al jugador al menú, salvo que termine la partida. No es obligatorio atacar, defenderse y curarse en ese orden: la elección depende del estado del combate.

## 2. Flujo general del videojuego

```mermaid
flowchart TD
    A([Inicio]) --> B[Seleccionar héroe]
    B --> C[Primer encuentro: Goblin]
    C --> D{Elegir acción}
    D -->|1, 2 o 4| E[Atacar, defender o especial]
    E --> V{¿Acción válida?}
    V -->|Sí| F{¿Ambos siguen vivos?}
    V -->|No| H
    F -->|Sí| G[Contraataque enemigo]
    F -->|No| H{¿Enemigo derrotado?}
    G --> H
    H -->|Sí, recompensa pendiente| I[Botín automático: oro y victoria]
    I --> J[Comprobar subida de nivel]
    H -->|No o ya recompensado| K{¿Héroe vivo?}
    J --> K
    K -->|Sí| D
    K -->|No| Z([Game Over])
    D -->|3| L[Intentar curarse con poción]
    D -->|5 o 6| M[Consultar inventario o estadísticas]
    L --> D
    M --> D
    D -->|7| N{¿Enemigo derrotado y recompensado?}
    N -->|Sí| O[Crear siguiente enemigo]
    N -->|No| P[Mostrar aviso]
    O --> D
    P --> D
    D -->|0| Q([Salir])
    classDef victory fill:#d1fae5,stroke:#16805a,color:#123b2b
    classDef danger fill:#fee2e2,stroke:#b91c1c,color:#601010
    class I,J victory
    class Z danger
```

### Rotación de enemigos

```mermaid
flowchart LR
    subgraph F1[Fase I]
        G1[Goblin] --> D1[Dragón] --> G1
    end
    subgraph F2[Fase II]
        G2[Goblin] --> D2[Dragón] --> E[Esqueleto] --> O[Orco] --> G2
    end
```

El siguiente encuentro no empieza automáticamente: el jugador debe pulsar **7** después de derrotar al enemigo y recibir su recompensa. La vida y los recursos del héroe se conservan entre encuentros.

## 3. Acciones del menú

| Tecla | Acción | Efecto | ¿Contraataque? |
|:---:|---|---|:---:|
| `1` | Atacar | Resta al enemigo la fuerza de ataque del héroe. | Sí, si ambos viven |
| `2` | Defender | No causa daño. Reduce a la mitad el daño del siguiente golpe enemigo (división entera). | Sí, reducido |
| `3` | Poción | Recupera hasta 30 HP sin superar la vida máxima. Consume una poción si la curación es válida. | No |
| `4` | Especial | Causa el doble del ataque base a cambio de 10 HP propios. Requiere tener más de 10 HP y un enemigo vivo. | Sí, si el especial es válido y ambos viven |
| `5` | Inventario | Muestra oro y pociones. | No |
| `6` | Estadísticas | Muestra victorias y nivel. | No |
| `7` | Encuentro | Crea el siguiente enemigo si el anterior está derrotado y recompensado. | No |
| `0` | Salir | Termina la partida. | No |

### Ejemplo de combate: Guerrero contra Goblin

| Acción | Vida del Guerrero | Vida del Goblin | Pociones | Oro |
|---|---:|---:|---:|---:|
| Inicio | 100/100 | 60/60 | 3 | 0 |
| `1` Atacar: 20 de daño y recibir 12 | 88/100 | 40/60 | 3 | 0 |
| `2` Defender: recibir solo 6 | 82/100 | 40/60 | 3 | 0 |
| `3` Poción: recuperar 18 hasta el máximo | 100/100 | 40/60 | 2 | 0 |
| `4` Especial: gastar 10 HP y causar 40 | 90/100 | 0/60 | 2 | 25 |
| `7` Nuevo encuentro: Dragón | 90/100 | 100/100 (Dragón) | 2 | 25 |

Esta secuencia es una demostración de las mecánicas, no una estrategia óptima para ganar.

**Contraataque:** el enemigo responde automáticamente a las opciones 1, 2 y 4 si ambos personajes siguen vivos. Si el ataque del jugador derrota al enemigo, este ya no puede responder. Defender consume el turno: el enemigo golpea inmediatamente con daño reducido. Si el especial se rechaza por falta de vida, no hay contraataque.

**Botín (loot):** la recompensa se entrega automáticamente una sola vez por enemigo derrotado. Suma oro y una victoria; no hay que pulsar ninguna tecla para recogerla.

**Progresión:** cada dos victorias se sube un nivel y se añaden 10 HP tanto a la vida máxima como a la actual. El ataque base no aumenta con el nivel.

## 4. Flujo de un turno de combate

```mermaid
flowchart TD
    A([Menú de acciones]) --> B{¿Qué pulsa el jugador?}
    B -->|1| C[Ataque base]
    B -->|2| D[Activar defensa]
    B -->|4| E[Intentar especial: coste 10 HP y daño doble]
    C --> F{¿Héroe y enemigo vivos?}
    D --> F
    E --> V{¿Especial válido?}
    V -->|Sí| F
    V -->|No| K
    F -->|Sí| G{¿Defensa activa?}
    G -->|Sí| H[Recibir mitad del ataque enemigo]
    G -->|No| I[Recibir ataque enemigo completo]
    H --> J[Consumir defensa]
    I --> J
    F -->|No| K{¿Enemigo derrotado y sin recompensar?}
    J --> K
    B -->|3| L[Intentar curar y consumir poción]
    B -->|5 o 6| M[Consultar información]
    B -->|7| N[Intentar cambiar de enemigo]
    L --> K
    M --> K
    N --> K
    K -->|Sí| O[Entregar oro y sumar victoria]
    K -->|No| P[Comprobar nivel]
    O --> P
    P --> R{¿Héroe vivo?}
    R -->|Sí| A
    R -->|No| S([Game Over])
    B -->|0| T([Salir])
    classDef victory fill:#d1fae5,stroke:#16805a,color:#123b2b
    classDef danger fill:#fee2e2,stroke:#b91c1c,color:#601010
    class O victory
    class S danger
```

En C++, `main.cpp` coordina las acciones del jugador y llama a `enemyTurn()`, `loot()` y `levelUp()` según el flujo mostrado. El ataque del héroe y el del enemigo se calculan mediante sus métodos virtuales `power()`, y el botín mediante `reward()`: las reglas del combate no necesitan conocer la clase concreta de cada personaje.
