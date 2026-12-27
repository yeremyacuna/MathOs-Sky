<div align="center">
  
<img src="MathOs-Sky_Desktop/Resources/upc_icon.png" alt="UPC" width="120" height="118" />

# MathOs-Sky

### Planificación de Rutas Académicas mediante el Problema del Agente Viajero

[![Estado](https://img.shields.io/badge/estado-web_validada%20%7C%20desktop_en_desarrollo-orange)](https://github.com/yeremyacuna/MathOs-Sky)
[![C++](https://img.shields.io/badge/C++-00599C?logo=cplusplus&logoColor=white)](https://github.com/yeremyacuna/MathOs-Sky)
[![Windows Forms](https://img.shields.io/badge/Windows_Forms-0078D4?logo=windows&logoColor=white)](https://github.com/yeremyacuna/MathOs-Sky)

**Matemática Computacional** • Universidad Peruana de Ciencias Aplicadas (UPC) • Ciclo 4

[Demo web](https://yeremyacuna.github.io/MathOs-Sky/) • [Releases](https://github.com/yeremyacuna/MathOs-Sky/releases) • [Documentación](#descripción) • [Instalación](#instalación)

</div>

---

## Descripción

**MathOs-Sky** es una aplicación que planifica rutas académicas entre departamentos del Perú utilizando grafos no dirigidos y ponderados, ciclos hamiltonianos y el algoritmo de fuerza bruta. El sistema encuentra el recorrido óptimo que permite visitar cada destino una sola vez, regresar al punto de partida y minimizar la distancia, el tiempo o el costo total.

La aplicación representa cada destino como un nodo y cada conexión disponible como una arista ponderada. El proyecto conserva dos implementaciones independientes del núcleo matemático: una versión de escritorio en C++ y la versión web del Grupo 05 en JavaScript. La interfaz de escritorio permanece en desarrollo; la versión web permite resolver escenarios automáticos y manuales, visualizar matrices y recorrer las soluciones.

### Estado actual — escritorio

- Grafo no dirigido y ponderado de 5 a 10 nodos
- Pesos positivos y finitos para tres métricas:
  - Distancia estimada en kilómetros
  - Tiempo estimado de viaje
  - Costo estimado en soles
- Matrices de adyacencia, distancia, tiempo y costo
- Rutas canónicas con origen fijo y eliminación de ciclos inversos
- Solucionador TSP por fuerza bruta
- Detección de rutas válidas e inválidas
- Selección determinista del ciclo mínimo según la métrica elegida
- Diagnóstico de las conexiones mínimas faltantes
- Evaluación detallada bajo demanda de una ruta
- Formulario interno `TestForm` para pruebas visuales del núcleo

### Funcionalidades pendientes — escritorio

- Catálogo definitivo de departamentos del Perú y prevención de selecciones repetidas
- Construcción manual y generación aleatoria desde la aplicación
- Capa `Services` para comunicar la interfaz con el núcleo
- Integración de los resultados con `MainForm`
- Visualización final del grafo y reproducción interactiva
- Pruebas automatizadas permanentes

---

## Tecnologías

<div align="center">

| Versión Desktop | Versión Web |
|:---------------:|:------------------:|
| ![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white) | ![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white) |
| ![Windows Forms](https://img.shields.io/badge/Windows_Forms-0078D4?style=for-the-badge&logo=windows&logoColor=white) | ![CSS3](https://img.shields.io/badge/CSS3-1572B6?style=for-the-badge&logo=css3&logoColor=white) |
| ![Visual Studio](https://img.shields.io/badge/Visual_Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white) | ![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black) |

</div>

> La versión web se integra a partir del trabajo del equipo, disponible originalmente en [SamuelR2107/MathOs-Sky](https://github.com/SamuelR2107/MathOs-Sky). Se conserva el crédito de todo el Grupo 05; la integración no atribuye de forma individual el trabajo de los demás integrantes.

---

## Equipo de Desarrollo

<table align="center">
  <tr>
    <td align="center">
      <b>Yeremy</b><br>
      <sub><a href="https://github.com/yeremyacuna">@yeremyacuna</a></sub>
    </td>
    <td align="center">
      <b>Katia</b><br>
      <sub><a href="https://github.com/">@katia</a></sub>
    </td>
    <td align="center">
      <b>Melissa</b><br>
      <sub><a href="https://github.com/Melsy23">@Melsy23</a></sub>
    </td>
  </tr>
  <tr>
    <td align="center">
      <b>Salvador</b><br>
      <sub><a href="https://github.com/Salvarcc">@Salvarcc</a></sub>
    </td>
    <td align="center">
      <!-- Celda central -->
    </td>
    <td align="center">
      <b>Samuel</b><br>
      <sub><a href="https://github.com/SamuelR2107">@SamuelR2107</a></sub>
    </td>
  </tr>
</table>

---

## Estructura del Proyecto

```text
MathOs-Sky/
├── MathOs-Sky.slnx
├── MathOs-Sky_Desktop/
│   ├── Forms/                  # Interfaz Windows Forms
│   ├── Models/                 # Grafo y contratos de resultados
│   ├── Algorithms/             # Rutas, TSP, diagnóstico y trazas
│   ├── Services/               # Reservado para la integración futura
│   ├── Resources/              # Recursos visuales
│   └── main.cpp                # Punto de entrada
├── tests/
│   ├── TestForm.h              # Consola visual interna
│   ├── TestForm.cpp
│   └── TestForm.resx
├── docs/                      # Sitio publicado + documentación de arquitectura
├── MathOs-Sky_Web/             # Aplicación web del equipo
│   ├── index.html
│   ├── css/
│   ├── js/                     # Modelo, motor matemático, Worker e interfaz
│   ├── scripts/                # Servidor local, generación y verificación
│   ├── tests/                  # Pruebas y fixtures del motor web
│   ├── package.json
│   └── README.md
├── .github/workflows/pages.yml # Validación de la copia publicada
└── README.md
```

---

## Instalación

### Versión web

La versión original del equipo se puede abrir en [MathOs-Sky Web](https://samuelr2107.github.io/MathOs-Sky/). La versión web de este repositorio está publicada en [GitHub Pages](https://yeremyacuna.github.io/MathOs-Sky/). El primer despliegue se verificó el 24 de diciembre de 2026 con 135 pruebas Node aprobadas y una ejecución real del recorrido óptimo de cinco destinos.

Para desarrollo local, usa Node.js 22 o posterior:

```bash
cd MathOs-Sky_Web
node scripts/servidor.js
```

Abre `http://127.0.0.1:4173/MathOs-Sky/`. No requiere instalar dependencias. Las rutas estimadas son académicas y no corresponden a tarifas ni itinerarios comerciales.

```bash
node --test tests/*.test.js
node scripts/preparar-publicacion.js
node scripts/verificar-publicacion.js
```

GitHub Pages usa **Deploy from a branch**, rama `main`, carpeta `/docs`. El código fuente web permanece en `MathOs-Sky_Web/`; la copia estática en `docs/` se valida contra los archivos generados en CI. La documentación de arquitectura existente se conserva en `docs/architecture/`. Para actualizar la copia publicada, después de generar y verificar `publicacion/`, ejecuta `cp -R publicacion/. ../docs/` desde `MathOs-Sky_Web/` y revisa los cambios antes de confirmar. Ver [guía web](MathOs-Sky_Web/README.md).


### Versión C++ (Windows)

El programa se encuentra actualmente en desarrollo. Cuando se publique la primera versión ejecutable:

1. Descarga el último archivo disponible desde [Releases](https://github.com/yeremyacuna/MathOs-Sky/releases)
2. Extrae el archivo ZIP
3. Ejecuta `MathOs-Sky.exe`

### Compilar desde el código fuente
```bash
# Clonar repositorio
git clone https://github.com/yeremyacuna/MathOs-Sky.git
cd MathOs-Sky

# Abrir la solución en Visual Studio
# Compilar en modo Debug o Release (x64)
```

### Consola visual de pruebas

`MainForm` es el formulario activo en `main.cpp`. Para ejecutar temporalmente la consola visual, comenta la linea de `MainForm` y descomenta la linea adyacente de `TestForm`; al terminar, restaura ambas lineas.

`TestForm` utiliza directamente las APIs de `Models` y `Algorithms`. No sustituye las futuras pruebas automatizadas ni forma parte de la interfaz final.

---

## Contribuciones

Este es un proyecto académico. Los integrantes del Grupo 05 pueden colaborar mediante ramas de trabajo:

1. Crea una rama para la funcionalidad
2. Registra los cambios con commits descriptivos
3. Abre un Pull Request hacia `main`
4. Solicita la revisión de otro integrante antes de fusionar

---

<div align="center">

**Desarrollado por el equipo MathOs-Sky**

</div>
