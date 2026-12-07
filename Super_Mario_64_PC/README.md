# Super Mario 64 PC

Starter técnico para un proyecto nativo de Windows, escrito en C y usando Win32 + WGL/OpenGL.
No requiere MSYS2 en el PC del usuario. El flujo de GitHub Actions compila con las herramientas
de Visual Studio que ya vienen en el runner de Windows.

## Estado actual: prototipo de arranque (0.1)

Este proyecto **todavía no es un port jugable de Super Mario 64**. Por ahora crea una ventana
Windows y limpia el framebuffer OpenGL. No contiene código, niveles, música, modelos ni texturas
de Nintendo; tampoco lee una ROM.

## Compilar automáticamente

1. Crea un repositorio vacío en GitHub.
2. Sube todos los archivos de esta carpeta al repositorio.
3. Abre la pestaña **Actions**.
4. Ejecuta **Build Windows executable** con **Run workflow**.
5. Descarga el artefacto `SuperMario64PC-Windows-x64`.

El ejecutable estará dentro del artefacto descargado.

## Compilar localmente (opcional)

Con CMake y Visual Studio Build Tools instalados:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

## Próximas etapas

- Definir el formato y la validación de los recursos base proporcionados legalmente por el usuario.
- Implementar el bucle de juego, temporización y entrada.
- Implementar matemáticas, colisiones, cámara y controlador de personaje.
- Diseñar un importador de recursos compatible con el proyecto y sus licencias.
- Añadir audio, menús, guardado y opciones gráficas.

No subas una ROM a un repositorio público. No se incluye ni se distribuye ninguna ROM en este proyecto.
