<p align="center">
  <pre>
███╗   ███╗ █████╗ ████████╗███████╗     █████╗ ███████╗ ██████╗██╗██╗
████╗ ████║██╔══██╗╚══██╔══╝██╔════╝    ██╔══██╗██╔════╝██╔════╝██║██║
██╔████╔██║███████║   ██║   █████╗      ███████║███████╗██║     ██║██║
██║╚██╔╝██║██╔══██║   ██║   ██╔══╝      ██╔══██║╚════██║██║     ██║██║
██║ ╚═╝ ██║██║  ██║   ██║   ███████╗    ██║  ██║███████║╚██████╗██║██║
╚═╝     ╚═╝╚═╝  ╚═╝   ╚═╝   ╚══════╝    ╚═╝  ╚═╝╚══════╝ ╚═════╝╚═╝╚═╝
  </pre>
</p>

<p align="center">
  <strong>🎮 Motor de juegos ASCII para terminal escrito en C++17</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C++-17-blue.svg?style=flat-square&logo=cplusplus" alt="C++17">
  <img src="https://img.shields.io/badge/Build-CMake-064F8C?style=flat-square&logo=cmake" alt="CMake">
  <img src="https://img.shields.io/badge/Platform-Linux-FCC624?style=flat-square&logo=linux&logoColor=black" alt="Linux">
  <img src="https://img.shields.io/badge/License-MIT-green.svg?style=flat-square" alt="License">
  <img src="https://img.shields.io/badge/Status-En%20Desarrollo-orange?style=flat-square" alt="Status">
</p>

---

## 📖 Descripción

**MateAscii** es un motor de juegos basado en arte ASCII diseñado para crear experiencias de juego retro en la terminal. Construido con una arquitectura moderna y escalable, proporciona todas las herramientas necesarias para desarrollar juegos de texto con facilidad.

### ✨ Características Principales

| Característica | Descripción |
|----------------|-------------|
| 🎬 **Sistema de Escenas** | Gestión dinámica de estados del juego (Menú, Juego, Pausa, etc.) |
| 🎨 **Motor de Renderizado** | Dibujo de caracteres, strings, cajas y líneas con soporte de colores |
| 🕹️ **Sistema de Entidades** | Clase base extensible para jugadores, enemigos y objetos |
| ⏱️ **Delta Time** | Actualizaciones independientes del framerate (~60 FPS) |
| 🎯 **Input Handling** | Manejo de entrada no bloqueante con soporte para teclado |

---

## 🏗️ Arquitectura

```
┌─────────────────────────────────────────────────────────────┐
│                         GAME                                │
│  ┌─────────────┐    ┌────────────────────────────────────┐  │
│  │   Canvas    │    │          SceneManager              │  │
│  │  (ncurses)  │    │  ┌────────────────────────────┐    │  │
│  │             │    │  │      Current Scene         │    │  │
│  │ • drawChar  │    │  │  ┌────────┐ ┌──────────┐   │    │  │
│  │ • drawBox   │    │  │  │ Input  │ │ Entities │   │    │  │
│  │ • colors    │    │  │  └────────┘ └──────────┘   │    │  │
│  └─────────────┘    │  └────────────────────────────┘    │  │
│                     └────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────┘
```

---

## 📁 Estructura del Proyecto

```
MateAscii/
├── 📄 CMakeLists.txt
├── 📄 README.md
│
├── 📂 include/
│   ├── 📂 core/
│   │   ├── Canvas.h          # Wrapper de renderizado
│   │   ├── Game.h            # Controlador principal
│   │   ├── Scene.h           # Clase base de escenas
│   │   ├── SceneManager.h    # Gestor de escenas
│   │   └── SceneType.h       # Enumeración de tipos
│   │
│   ├── 📂 entities/
│   │   ├── Entity.h          # Clase base de entidades
│   │   └── Player.h          # Entidad del jugador
│   │
│   └── 📂 scenes/
│       ├── GameScene.h       # Escena de juego
│       └── MenuScene.h       # Escena de menú
│
└── 📂 src/
    ├── main.cpp
    ├── 📂 core/
    ├── 📂 entities/
    └── 📂 scenes/
```

---

## 🚀 Instalación

### Requisitos Previos

- **Compilador C++17** (GCC 7+ / Clang 5+)
- **CMake** 3.14 o superior
- **ncurses** biblioteca de desarrollo

```bash
# Ubuntu/Debian
sudo apt install build-essential cmake libncurses5-dev

# Arch Linux
sudo pacman -S base-devel cmake ncurses

# Fedora
sudo dnf install gcc-c++ cmake ncurses-devel
```

### Compilación

```bash
# Clonar el repositorio
git clone https://github.com/MendozaNicolas/MateAscii.git
cd MateAscii

# Crear directorio de build
mkdir build && cd build

# Configurar y compilar
cmake ..
make

# Ejecutar
./MateAscii
```

### Modos de Compilación

```bash
# Debug (con símbolos de depuración)
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release (optimizado)
cmake -DCMAKE_BUILD_TYPE=Release ..
```

---

## 🎮 Controles

| Tecla | Acción |
|-------|--------|
| `W` / `↑` | Mover arriba |
| `S` / `↓` | Mover abajo |
| `A` / `←` | Mover izquierda |
| `D` / `→` | Mover derecha |
| `Enter` | Confirmar selección |
| `Q` | Salir del juego |

---

## 🎨 Sistema de Colores

El motor soporta 5 pares de colores predefinidos:

| Par | Color | Uso Recomendado |
|-----|-------|-----------------|
| 1 | ⬜ Blanco | Texto general |
| 2 | 🟩 Verde | Vida, éxito |
| 3 | 🟥 Rojo | Daño, peligro |
| 4 | 🟨 Amarillo | Advertencias, items |
| 5 | 🟦 Azul | UI, información |

---

## 📋 Game Loop

```cpp
while (isRunning) {
    // Calcular tiempo entre frames
    deltaTime = calculateDeltaTime();

    // Procesar entrada del usuario
    sceneManager.handleInput();

    // Actualizar lógica del juego
    sceneManager.update(deltaTime);

    // Renderizar frame
    sceneManager.render();

    // Limitar a ~60 FPS
    napms(16);
}
```

---

## 🔧 Crear una Nueva Escena

```cpp
// include/scenes/MyScene.h
#pragma once
#include "core/Scene.h"

class MyScene : public Scene {
public:
    MyScene(Canvas* canvas);

    bool init() override;
    void render() override;
    void update() override;
    void handleInput() override;
    void cleanup() override;
    void onEnter() override;
    void onExit() override;
};
```

---

## 📊 Roadmap

- [x] Sistema de escenas
- [x] Motor de renderizado básico
- [x] Sistema de entidades
- [x] Menú principal
- [x] HUD del jugador
- [ ] Sistema de colisiones
- [ ] Enemigos y combate
- [ ] Sistema de niveles
- [ ] Efectos de sonido
- [ ] Guardado/Carga de partidas
- [ ] Editor de mapas

---

## 🤝 Contribuir

Las contribuciones son bienvenidas. Por favor, sigue estos pasos:

1. Fork el proyecto
2. Crea una rama para tu feature (`git checkout -b feature/NuevaCaracteristica`)
3. Commit tus cambios (`git commit -m 'Añadir nueva característica'`)
4. Push a la rama (`git push origin feature/NuevaCaracteristica`)
5. Abre un Pull Request

---

## 📜 Licencia

Este proyecto está bajo la Licencia MIT. Ver el archivo `LICENSE` para más detalles.

---

<p align="center"
  <sub>Hecho con ❤️ y mucho ☕</sub>
</p>
