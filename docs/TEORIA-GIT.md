# Git y GitHub

## 1. El problema de compartir el mismo código: tres desarrolladores, tres carpetas

Imagina que Ana programa el combate, Bruno las pociones y Carla los enemigos. Todos reciben el mismo ZIP. Al final aparecen `juego-final`, `juego-final-2` y `juego-final-ahora-si`. ¿Qué versión incluye las tres mejoras? ¿Qué pasa si dos personas modifican la misma función?

**¿Cómo juntaríais los cambios sin perder ninguno?**

Git registra versiones del proyecto, permite comparar cambios, recuperar versiones anteriores y combinar aportaciones. Es útil también trabajando solo: puedes experimentar y volver atrás. No sustituye una copia de seguridad externa si el único repositorio está en tu ordenador.

## 2. Git y GitHub no son lo mismo

**Git** es un sistema distribuido de control de versiones; funciona localmente sin conexión.

- Git sería el sistema de partidas guardadas del desarrollo, y los commits los puntos de control.
- Un commit no es simplemente copiar una carpeta: registra una instantánea identificable con historial y metadatos

**GitHub** aloja repositorios y ofrece herramientas de colaboración: Issues, Pull Requests, revisiones y automatización. GitHub no es imprescindible para usar Git.

- GitHub sería el servidor del estudio donde se comparten esas partidas.

### 2.1. Clonar frente a inicializar

```mermaid
flowchart LR
 A[Carpeta nueva] -->|git init| B[Repositorio local vacío]
 C[Repositorio GitHub existente] -->|git clone| D[Archivos + historial + origin]
```

En Miyamoto Studio usamos exclusivamente `git clone`. `git init` se explica para distinguir conceptos, no se ejecuta en esta práctica. Descargar un ZIP no conserva el historial Git.

### 2.2. Identidad frente a autenticación

`user.name` y `user.email` identifican al autor; no conceden acceso. El login HTTPS autoriza operaciones remotas. En el aula usamos configuración `--local` y cerramos las sesiones al finalizar. Consulta [GIT.md](GIT.md) para los pasos concretos.

## 3. Las tres zonas locales y el remoto

```mermaid
flowchart LR
 A[Archivos de trabajo] -->|git add| B[Staging area]
 B -->|git commit| C[Repositorio local]
 C -->|git push| D[GitHub]
 D -->|git fetch| C
```

![Git](./assets/git.svg)

- `git add` prepara los cambios para el siguiente commit.
- `git commit` registra la instantánea preparada.
- `git push` publica commits en una rama remota.
- `git fetch` descarga información y objetos remotos sin integrar en la rama activa.
- `git pull` combina fetch e integración (merge o rebase según configuración). Aquí usamos `--ff-only` para actualizar main sin crear merges locales inesperados.

## 4. Uso de ramas: trabajar sin romper el juego oficial en main

- Una rama es una línea de trabajo del proyecto.
- `HEAD` indica normalmente en qué rama estás. Cada commit guarda tus cambios y actualiza esa rama.
- `main` suele ser la rama principal, donde el equipo reúne el trabajo.

```mermaid
gitGraph
 commit id: "Prototipo"
 branch feat/attack
 checkout feat/attack
 commit id: "Ataque"
 checkout main
 branch feat/heal
 checkout feat/heal
 commit id: "Pociones"
 checkout main
 merge feat/attack
 merge feat/heal
```

### Comandos fundamentales

- **Crear rama:** `git switch -c feat/da-05-attack`.
- **Cambiar de rama:** `git switch <rama>`.
- **Ver ramas:** `git branch`.
- **Borrar rama:** `git branch -d feat/<rama>`.
- **Fusionar rama:** `git merge feat/<rama>`.
- **Descarga cambios remotos de la rama:** `git fetch origin <rama>`.
- **Traer cambios y fusionar de main:** `git switch main` y `git pull --ff-only origin main` (para actualizar main).
- **Subir rama**: `git push -u origin <rama>`.

```mermaid
sequenceDiagram
 participant D as Desarrollador
 participant L as Git local
 participant R as GitHub
 participant T as Tech Lead
 D->>L: switch -c / add / commit
 L->>R: push de rama
 D->>R: Abrir PR
 T->>R: Revisar e integrar tras CI y aprobación
 R-->>L: pull de main tras merge
```

Crear una rama no crea un commit; publicar una rama no modifica main; aprobar una PR no equivale a fusionarla. Cada compañero debe actualizar su copia local después del merge.

![Animación de ramas y Pull Request](./assets/ramas-git.gif)

## 5. Issues, PR y revisión

- Una **Issue** describe el trabajo y sus criterios de aceptación.
- Un **Project** organiza el trabajo.
- Una **PR** propone integrar una rama en otra; no es un comando de Git ni implica que se haya hecho merge. El revisor examina diferencias, pide correcciones o aprueba.
- **GitHub Actions** compila automáticamente en este proyecto; compilar no demuestra que la lógica sea correcta.

  **Base**: `main`. <----> **Compare**: rama de la tarea.
  - `Closes #N` enlaza la Issue real y permite cerrarla al integrar en la rama predeterminada. El número DA interno no tiene por qué coincidir con N.

### 5.1. Permisos en nuestro proyecto

| Acción                              | Desarrollador | Tech Lead                   |
| ----------------------------------- | ------------- | --------------------------- |
| Crear rama, commit y push a su rama | Sí            | Sí                          |
| Abrir PR y revisar                  | Sí            | Sí                          |
| Fusionar main                       | No            | Sí, tras cumplir los checks |
| Push directo a main                 | No            | No                          |

Estas son las reglas docentes previstas; el profesor verificará los Rulesets activos. Las tarjetas del Project reflejan el estado del trabajo, no sustituyen los commits. Los XP se anotan después del merge.

## 6. Flujo de trabajo

[Abrir simulador interactivo de Git](./simulador-git.html) — descarga/abre el HTML en el navegador local; GitHub no ejecuta su JavaScript en la vista del repositorio.

![Animación del ciclo de Git](./assets/ciclo-git.gif)

```bash
git switch main
git pull --ff-only origin main
git switch -c feat/da-05-attack
# Editar, compilar y comprobar
git status
git add src/attack.cpp
git commit -m "feat: implement attack"
git push -u origin feat/da-05-attack
```

Luego:

- Abrir PR en GitHub.
- Revisar y corregir si procede.
- Fusionar.

Después:

```bash
git switch main
git pull --ff-only origin main
```

Si todavía estás trabajando en otra rama y necesitas las contribuciones nuevas:

```bash
git switch feat/mi-tarea
git fetch origin
git merge origin/main
```

Actualizar main local no actualiza automáticamente todas las ramas. Si el merge es correcto, publica tu rama actualizada con `git push`.

## 7. Conflictos

Dos equipos cambian la misma línea del README desde el mismo commit. El primero integra su PR. El segundo incorpora `origin/main` y recibe un conflicto.

```text
<<<<<<< HEAD
# Heroes Edition
=======
# Dragon Edition
>>>>>>> origin/main
```

- Elegid una solución consensuada, eliminad los marcadores, guardad, compilad si procede, ejecutad `git add README.md`, `git commit` y `git push`.
- Si queréis cancelar un merge en curso antes de terminarlo, `git merge --abort` puede restaurar el estado anterior (es mejor empezar con el directorio limpio).

No todo cambio concurrente genera conflictos: Git suele combinar cambios independientes. Tampoco todo merge sin conflicto es correcto funcionalmente.

[Guía práctica de la hackathon](GIT.md).
