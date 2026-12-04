# Flujo Git

```bash
git switch main
git pull --ff-only origin main
git switch -c feat/da-02-warrior
# Editar, compilar y probar
git status
git add include/warrior.h
git commit -m "feat: implement warrior power"
git push -u origin feat/da-02-warrior
```

Abre PR con base main, compare tu rama, descripción, pruebas y `Closes #N` (número real del Issue). Solicita revisión. Si tu rama sigue abierta y main cambia, guarda primero tus cambios con commit y ejecuta:

```bash
git fetch origin
git merge origin/main
git push
```

Tras el merge de tu PR:

```bash
git switch main
git pull --ff-only origin main
```

Cada nueva tarea empieza desde main actualizado. Si trabajáis en pareja, alternad conductor y observador; el siguiente ticket debe publicarlo otra persona.
