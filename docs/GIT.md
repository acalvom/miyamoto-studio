# Git — Guía práctica de Miyamoto Studio

[Teoría y simuladores](TEORIA-GIT.md) · [Repositorio](https://github.com/acalvom/miyamoto-studio) · [Misiones](https://github.com/acalvom/miyamoto-studio/issues)

## 0. Puesta en marcha

- [ ] Inicia sesión en GitHub con tu propia cuenta y facilita tu nombre de usuario al profesor.
- [ ] Acepta la invitación al repositorio y al Project (son accesos independientes).
- [ ] Abre el README y localiza las Issues y el tablero de trabajo.
- [ ] Abre VS Code y una terminal Git Bash en Windows (o una terminal Bash en macOS/Linux).
- [ ] Comprueba Git y el compilador:

```bash
git --version
g++ --version
```

## 1. Clonar el videojuego

En GitHub: **Code → HTTPS → copiar URL**.
En la terminal, desde una carpeta de trabajo ejecuta:

```bash
git clone https://github.com/acalvom/miyamoto-studio.git
cd miyamoto-studio
```

Abre esa carpeta en VS Code (File → Open Folder). Ya tienes el repositorio local listo.

```mermaid
flowchart TD
 A[GitHub: archivos e historial] -->|git clone| B[Tu carpeta de trabajo]
 B --> C[Archivos C++ y documentación]
 B --> D[.git: historial y origin]
```

## 2. Identidad y autenticación en Git

Dentro del repositorio, configura tu identidad **local**, no global. Sustituye los ejemplos por tus datos; puedes usar tu correo noreply de GitHub (Settings → Emails).

```bash
git config --local user.name "Tu Nombre"
git config --local user.email "tu@email.com"
git config --local user.name
git config --local user.email
```

```mermaid
flowchart LR
 A[clone o push] --> B{¿Requiere login?}
 B -->|Sí| C[Gestor de credenciales]
 C --> D[Navegador: tu cuenta]
 D --> E[Acceso autorizado]
 B -->|No| E
```

## 3. Comandos básicos

```bash
git status
git branch
git remote -v
git log --oneline -8
```

Comprueba que estás en `main`, que `origin` apunta a Miyamoto Studio y que no tienes cambios pendientes.

Desde la raíz, en Git Bash (Windows):

```bash
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude src/*.cpp -o arena.exe
./arena.exe
```

En macOS/Linux con Clang:

```bash
clang++ -std=c++17 -Wall -Wextra -Werror -Iinclude src/*.cpp -o arena
./arena
```

Elige 1 (Guerrero) y 0 para salir.

## 4. Una historia de usuario por rama, y una Pull Request por rama

```mermaid
flowchart TD
 A[Issue: elegir y asignar] --> B[In Progress]
 B --> C[Actualizar main y crear rama]
 C --> D[Implementar y probar]
 D --> E[add / commit / push]
 E --> F[PR: In Review]
 F --> G{Revisión y CI correctas}
 G -->|No| D
 G -->|Sí| H[Tech Lead: merge]
 H --> I[Done y XP]
 I --> A
```

### 4.1. Elegir tarea y crear rama

Asígnate la Issue en GitHub, mueve la tarjeta a In Progress y copia el nombre de rama que figura en ella. Ejemplo: DA-05, combate básico (no uses esta rama si tu misión es otra).

```bash
git switch main
git pull --ff-only origin main
git switch -c feat/da-05-attack
```

### 4.2. Programar, revisar y guardar

Edita solo el archivo de la misión. Compila y comprueba el resultado manualmente. Después:

```bash
git status
git diff
git add src/attack.cpp
git commit -m "feat: implement basic attack"
git push -u origin feat/da-05-attack
```

- `add` selecciona cambios;
- `commit` los guarda localmente;
- `push` publica la rama. Para correcciones posteriores en la misma rama, repite add y commit, y utiliza `git push`.

### 4.3. Abrir la PR en el navegador

1. Abre el repositorio y pulsa **Compare & pull request** (o Pull requests → New pull request).
2. Base: `main`. Compare: tu rama. Comprueba Files changed.
3. Escribe un título claro, describe tus cambios y las pruebas manuales que realmente has realizado.
4. Incluye `Closes #5` para este ejemplo. Usa el número real de GitHub, no necesariamente el identificador DA (DA-16 es #18).
5. Solicita revisión al Tech Lead.
6. Si hay observaciones, corrige en la misma rama y publica nuevos commits. No abras otra PR para la misma corrección.
7. Solo el Tech Lead fusiona una vez revisada la funcionalidad y con CI verde. La CI no garantiza que la lógica sea correcta.

```text
Base: main  ←  Compare: feat/da-05-attack
```

### 4.4. Tras el merge

Cuando el profesor confirme la integración, comprueba que la Issue está Done. Los XP se conceden una sola vez por misión fusionada.

```bash
git switch main
git pull --ff-only origin main
```

Opcionalmente, borra la rama local solo si está fusionada con `git branch -d feat/da-05-attack`. Cada nueva misión empieza desde main actualizado. Rotad conductor, observador/revisor y responsable de Git si sois tres; cada alumno debe practicar el flujo.

## 5. Si main cambia mientras estás trabajando

No necesitas sincronizar por cada PR. Hazlo cuando el profesor anuncie una dependencia o al cerrar la ronda. Si tu rama sigue abierta, guarda primero los cambios propios con un commit (solo tus archivos), verifica que `git status` esté limpio y permanece en tu rama:

```bash
git fetch origin
git merge origin/main
```

Recompila, prueba y publica con `git push` (si es el primer push, usa `-u origin` y el nombre de tu rama). Si hay conflicto o pull/push rechazado, para y avisa al profesor. No uses `reset --hard` ni `push --force`.

Referencias: [Credenciales HTTPS](https://docs.github.com/es/get-started/git-basics/caching-your-github-credentials-in-git) · [Invitaciones](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/repository-access-and-collaboration/inviting-collaborators-to-a-personal-repository).
