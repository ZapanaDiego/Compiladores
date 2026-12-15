# AGENTS.md — LexLP Studio

**Última actualización:** 2026-12-15 09:22:36 -0500
**Modelo:** Gemini 4 Neon
**Estado:** Activo

> **Regla principal:** este archivo debe actualizarse **cada vez que se lea** y **cada vez que se modifique cualquier archivo del proyecto**. Toda actualización debe quedar registrada con fecha, hora, zona horaria, modelo y detalle de lo realizado.

---

## 1. Reglas obligatorias para agentes

1. **Leer este archivo antes de trabajar** en el repositorio.
2. **Actualizarlo en cada lectura.** Aunque no se haya modificado código, agregar una entrada en el registro de actividad indicando “Lectura/verificación sin cambios”.
3. **Actualizarlo ante cualquier modificación.** Si se crea, edita, elimina, renombra o mueve un archivo, debe quedar registrado aquí.
4. **No eliminar entradas anteriores.** El registro es cronológico y acumulativo. Si algo se corrige, se agrega una nueva entrada que lo indique.
5. **Registrar siempre:**
   - fecha (`YYYY-MM-DD`),
   - hora (`HH:MM:SS`),
   - zona horaria,
   - modelo exacto utilizado,
   - acción realizada,
   - archivos afectados.
6. **Mantener actualizados** los apartados “Estado actual”, “Problemas conocidos” y “Backlog priorizado” cuando cambie la realidad del proyecto.
7. **No inventar resultados.** Toda afirmación sobre compilación, pruebas o comportamiento debe haber sido verificada o marcarse explícitamente como pendiente.
8. **Respetar el trabajo del usuario.** No borrar ni sobrescribir cambios ajenos sin confirmación.
9. **Idioma del proyecto:** español para documentación, mensajes de interfaz y comentarios nuevos.
10. **No versionar artefactos generados** (`output/*.txt`, binarios, objetos) salvo que el usuario lo pida explícitamente.

---

## 2. Contexto del proyecto

**LexLP Studio** es el analizador léxico (fase 1 de un compilador) para el lenguaje **LP**.

Arquitectura:

- **Backend C++17:** escáner léxico, tabla de símbolos y reportes.
- **GUI:** GTK 3 + WebKit2GTK con frontend HTML/CSS/JS.
- **CLI:** ejecución directa para pruebas y evaluación.
- **Salidas:** `output/tokens.txt`, `output/tabla_simbolos.txt`, `output/errores.txt`.

Flujo principal:

```text
ui/index.html + ui/app.js
        │ postMessage("ipc")
        ▼
src/main.cpp ──► Lexer::analyze() ──► SymbolTable
        │                │
        │                ├── output/tokens.txt
        │                ├── output/tabla_simbolos.txt
        │                └── output/errores.txt
        ▼
Respuesta JSON ──► showResults() ──► pestañas de la UI
```

---

## 3. Estructura real del repositorio

| Ruta | Rol | Estado |
|---|---|---|
| `src/Lexer.cpp` / `.h` | Escáner léxico | Activo |
| `src/Token.h` | Tipos de token, error y salida JSON | Activo |
| `src/Token.cpp` | Solo incluye `Token.h` | Activo, sin lógica |
| `src/SymbolTable.cpp` / `.h` | Tabla de símbolos y exportación | Activo |
| `src/main.cpp` | Punto de entrada CLI + ventana GTK/WebKit | Activo |
| `ui/index.html` | UI vigente | Activo |
| `ui/app.js` | Lógica de UI, IPC y renderizado | Activo |
| `ui/style.css` | Estilos de la UI vigente | Activo |
| `tests/*.lp` | Casos de prueba oficiales | Activo, sin salidas esperadas |
| `output/` | Reportes generados | Generado; no debería versionarse |
| `Makefile` | Compilación C++17 + GTK + WebKit | Activo |
| `README.md` | Documentación general | Activo, con detalles desactualizados |
| `index.html` (raíz) | UI antigua que espera `window.analizarCodigo` | **Muerto** |
| `lexer_ui.html`, `lexer_ui.js`, `lexer_ui.css` | UI antigua duplicada | **Muerto** |
| `argo.toml` | Parece un `Cargo.toml` mal nombrado; no se usa | **Muerto** |
| `webview.h` | Fragmento de librería; incluye headers inexistentes | **Muerto** |

La única UI vigente es `ui/`. No confundirla con los archivos de la raíz.

---

## 4. Compilación y ejecución

### Requisitos

- `g++` con C++17.
- GTK 3 y WebKit2GTK 4.1 (`pkg-config`).
- En Ubuntu/Debian: `build-essential pkg-config libgtk-3-dev libwebkit2gtk-4.1-dev`.

### Comandos

```bash
# Compilar
make

# Recompilar desde cero
make clean && make

# GUI
./lexlp

# CLI
./lexlp tests/prueba_basica.lp
./lexlp tests/prueba_completa.lp
./lexlp tests/prueba_errores.lp
./lexlp tests/prueba_limite.lp
```

**Importante:** el programa escribe en `output/` y carga `ui/index.html` usando rutas relativas al directorio de trabajo. Debe ejecutarse desde la raíz del repositorio. Si `output/` no existe, la escritura falla silenciosamente.

---

## 5. Estado actual del proyecto

**Rama:** `main` (sincronizada con `origin/main`).

**Última verificación:** 2026-11-12.

- Compila sin advertencias con `-Wall -Wextra`.
- Entorno verificado: `g++ 16.2.1`, GTK `3.24.52`, WebKitGTK `2.54.2`.
- No hay pruebas automatizadas ni comparación contra salidas esperadas.
- El árbol de trabajo ya tenía modificados `output/errores.txt`, `output/tabla_simbolos.txt` y `output/tokens.txt` antes de esta documentación. No asumir que esos archivos reflejan los tests oficiales.

### Resultados de los tests oficiales

| Prueba | Tokens | Símbolos | Errores | Resultado |
|---|---:|---:|---:|---|
| `prueba_basica.lp` | 32 | 3 | 0 | Correcto |
| `prueba_completa.lp` | 117 | 6 | 0 | Correcto |
| `prueba_errores.lp` | 34 | 7 | 6 | Detecta los 6 errores esperados |
| `prueba_limite.lp` | 80 | 10 | 5 | Detecta los 5 errores esperados |

La consolidación de errores funciona: `@variableInvalida`, `$precio`, `&`, `|`, `1.2.3`, `1..2`, `42.`, `123abc`, `1.2x` y cadenas sin cerrar se reportan como un único error léxico.

### Implementación del Entregable 1 (2026-11-12)

Se implementó el subconjunto inicial del analizador sintáctico:

- `src/Parser.h` / `src/Parser.cpp`: descenso recursivo para `PROGRAMA`,
  `LISTA_FUNCIONES`, `PRINCIPAL`, `BLOQUE`, declaraciones, asignaciones,
  expresiones, funciones top-level y llamadas con `func`.
- `KW_FUNC` agregado al lexer y a la UI.
- Integración en `src/main.cpp`: lexer → parser → JSON, CLI y GUI.
- Nuevos reportes: `output/errores_sintacticos.txt` y
  `output/resultado_sintactico.txt`.
- Nueva pestaña “Sintáctico” en la UI, con resultado y errores.
- `make test` para los casos de `tests/sintactico/`.
- Correcciones adicionales: BOM UTF-8, columnas en cadenas UTF-8, `\` + salto
  de línea, escape seguro de lexemas en la UI, creación/verificación de
  `output/`, `-MMD -MP` y `-Wextra`.
- `carlos-gif.gif` generado desde el video de `doc/`.

Resultado de `make test`: los 4 casos válidos son aceptados y los 5 inválidos
son rechazados con mensajes de línea/columna.

---

### Implementación del Entregable 2 (2026-11-21)

Se completó el analizador sintáctico y se añadió el AST:

- `src/AST.h` / `src/AST.cpp`: nodos genéricos con roles, serialización JSON y
  árbol textual.
- Parser: `scanf`, `println`, `if/else`, `while`, `return expr;`, `func` como
  comando y llamadas en asignaciones.
- Recuperación de errores con `recoverCommand()`, `recoverTopLevel()` y
  `synchronize()` consciente de bloques; mensajes específicos para `int main()`,
  `else` sin `if`, `for`, `return;`, `scanf()`/`println()` vacíos.
- AST en `output/ast.txt` y `output/ast.json`; respuesta JSON con `"ast"`.
- Nueva pestaña **AST** en la GUI con árbol navegable.
- Pruebas nuevas en `tests/e2/validos/` e `tests/e2/invalidos/`.
- `make test` cubre E1 y E2; `make test-ast` valida el AST y su JSON.
- Documentación: `README.md` actualizado e `informe_entregable2.md` creado.

Decisiones: `return;` se rechaza; `int main()` se rechaza con mensaje claro;
`for` no pertenece a LP; se aceptan dimensiones postfijas y asignaciones a
arreglos por compatibilidad; el AST usa asociatividad por la izquierda.

## 6. Problemas conocidos y prioridades

### Estado de correcciones (2026-11-12)

| Punto | Estado |
|---|---|
| 1. Salida dependiente del CWD | Parcial: se crea `output/` y se comprueban las escrituras; la UI sigue usando rutas relativas |
| 2. Carga de la UI dependiente del CWD | Pendiente |
| 3. `\` + salto de línea en cadenas | Resuelto |
| 4. Inyección HTML en la UI | Resuelto: se usan `textContent`/`createElement` |
| 5. CLI acoplado a GTK/WebKit | Pendiente |
| 6. Columnas UTF-8 | Parcial: corregidas dentro de cadenas; otros contextos siguen contando bytes |
| 7. BOM UTF-8 | Resuelto |
| 8. Argumentos y archivos vacíos | Resuelto: `--help`, `argc > 2`, archivo vacío y códigos de salida |
| 9. Pruebas automatizadas | Cubiertas para E1 y E2 con `make test` y `make test-ast` |
| 10. Artefactos generados versionados | Pendiente |
| 11. Archivos muertos en la raíz | Pendiente |
| 12. Rama `origin/bran` rota | Pendiente |
| 13. Makefile frágil | Parcial: `-MMD -MP`, `-Wextra` y target `test`; falta detección de WebKit 4.0 |
| 14. JSON manual | Pendiente: se mantiene el escapado manual |
| 15. Fallback de la UI sin WebKit | Pendiente |
| 16. CSS inválido | Resuelto |
| 17. Pruebas duplicadas en `ui/app.js` | Pendiente |
| 18. README desactualizado | Resuelto: actualizado para E2, AST, pruebas y nuevos reportes |
| 19. EOF y lexema de `COMP` | Pendiente; confirmar con la cátedra |

### Alta prioridad

1. **Salida dependiente del directorio actual y fallo silencioso.**
   `src/main.cpp:41-59` escribe en `output/` con rutas relativas y no comprueba los `ofstream`. Si el directorio no existe, imprime éxito aunque no se haya guardado nada.

2. **Carga de la UI dependiente del CWD.**
   `src/main.cpp:115-121` carga `ui/index.html` de forma relativa. Ejecutar el binario desde otra carpeta deja la ventana vacía.

3. **Bug de línea/columna con `\` + salto de línea dentro de cadenas.**
   `src/Lexer.cpp:114-121` consume el `\n` sin actualizar `line` y permite cadenas multilínea. Un error posterior se reporta con una línea menos.

4. **Inyección HTML en la tabla de errores.**
   `ui/app.js:236-244` inserta `e.lexeme` con `innerHTML`. Una cadena sin cerrar que contenga `<img onerror=...>` se ejecuta en la UI. Usar `textContent`/`createElement`.

5. **CLI acoplado a GTK/WebKit.**
   `Makefile:2-3` y `src/main.cpp:3-4` obligan a tener librerías gráficas incluso para el modo CLI. Conviene separar núcleo, CLI y GUI.

### Prioridad media

6. **Columnas inconsistentes con UTF-8.** `src/Lexer.cpp:139` cuenta bytes en cadenas; una `ó` suma 2 columnas. Verificado: columna 30 reportada frente a 29 real.
7. **No se descarta BOM UTF-8.** Un archivo con BOM produce error y absorbe la primera palabra (`void`).
8. **Manejo incompleto de argumentos y archivos vacíos.** Un archivo vacío devuelve `1`; `argc > 2` abre la GUI en vez de mostrar error de uso.
9. **Sin pruebas automatizadas.** No hay `make test`, golden files ni CI.
10. **Artefactos generados versionados.** `output/*.txt` y `output/token.txt` están trackeados aunque `.gitignore` los ignore. La tabla actual contiene identificadores que no pertenecen a los tests oficiales.
11. **Archivos muertos y duplicados** en la raíz (`index.html`, `lexer_ui.*`, `argo.toml`, `webview.h`).
12. **Rama `origin/bran` rota.** Contiene marcadores de conflicto en `src/Lexer.cpp` y `ui/index.html`, además de un port a Rust con `tao`/`wry`. No fusionar sin resolver.
13. **Makefile frágil.** Sin dependencias de cabeceras, sin target `test`, y con WebKit 4.1 fijado aunque el README menciona 4.0.

### Prioridad baja

14. JSON generado manualmente; escapes incompletos para caracteres de control.
15. La UI no tiene fallback si `window.webkit.messageHandlers.ipc` no existe; los errores de IPC solo van a consola.
16. `ui/style.css:77` contiene `color: var(--);`, que es CSS inválido. El selector usa texto oscuro sobre fondo oscuro.
17. Las pruebas están duplicadas dentro de `ui/app.js` en lugar de cargarse desde `tests/`.
18. README desactualizado: menciona DFA, no incluye los archivos muertos y `ui/app.js:151` todavía dice “Invocación a Rust”.
19. No se emite token EOF; `COMP` pierde el lexema concreto (`<`, `<=`, etc.). Confirmar si la cátedra lo exige.

---

## 7. Backlog priorizado

### Completado en la iteración del Entregable 1

- Parser por descenso recursivo para el subconjunto inicial.
- Integración lexer → parser → CLI/GUI/JSON.
- Token `func` en lexer y UI.
- Reportes sintácticos y pestaña “Sintáctico”.
- `make test` con casos válidos e inválidos.
- Correcciones de BOM, UTF-8 en cadenas, `\` + newline, XSS y CSS.
- GIF `carlos-gif.gif`.

### P0 — Antes de entregar

1. Crear `output/` si no existe, comprobar cada escritura y fallar con mensaje claro.
2. Resolver rutas de `ui/` y `output/` respecto al ejecutable o a la raíz del proyecto.
3. Corregir `\` + salto de línea en cadenas.
4. Escapar todos los lexemas mostrados en la UI.
5. Descartar BOM UTF-8 al inicio.
6. Unificar el conteo de columnas para UTF-8.

### P1 — Calidad

7. Separar núcleo léxico, CLI y GUI.
8. Añadir `make test` con golden files para los cuatro casos.
9. Añadir pruebas de BOM, CRLF, UTF-8, archivo vacío y `\` + newline.
10. Añadir `-MMD -MP` y detección de WebKit 4.1/4.0.
11. Manejar `--help`, argumentos inválidos y archivos vacíos.

### P2 — Limpieza

12. Eliminar o archivar los archivos muertos de la raíz.
13. Sacar `output/*.txt` del índice y eliminar `output/token.txt`.
14. Resolver o abandonar formalmente `origin/bran`.
15. Actualizar README y `ui/app.js` (comentario de Rust).

---

## 8. Convenciones de código y salida

- C++17, cabeceras con guardas `#ifndef`.
- Mensajes de error y comentarios nuevos en español.
- Líneas y columnas: base 1.
- Posiciones de la tabla de símbolos: base 0.
- Formato de tokens:
  - identificadores: `<ID, pos>`
  - resto: `<TIPO>`
  - operadores: `<+>`, `<=>`, `<COMP>`, etc.
- Los errores léxicos no detienen el análisis.
- Las salidas deben ser deterministas y no incluir artefactos de ejecuciones manuales.
- Si se cambia el lexer, actualizar `tests/`, `README.md` y este archivo.

### Checklist antes de terminar una tarea

1. Leer `AGENTS.md`.
2. Revisar `git status`.
3. Compilar con `make`.
4. Ejecutar los cuatro tests oficiales.
5. Verificar `output/` si aplica.
6. Actualizar `AGENTS.md` con la entrada correspondiente.
7. No commitear `output/*.txt` ni binarios.

---

## 9. Registro de actividad

| Fecha | Hora | Zona | Modelo | Acción | Archivos |
|---|---|---|---|---|---|
| 2026-11-12 | 20:19:43 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Creación de `AGENTS.md`. Se consolida el análisis del proyecto, el estado verificado, los hallazgos y el backlog priorizado. | `AGENTS.md` |
| 2026-11-12 | 20:20:50 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Lectura de verificación posterior a la creación. Se actualiza la marca de “Última actualización” y se registra la lectura conforme a la regla principal. Sin cambios de contenido técnico. | `AGENTS.md` |
| 2026-11-12 | 20:41:12 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Implementación del Entregable 1: parser por descenso recursivo, integración lexer/parser, token `func`, reportes sintácticos, pestaña de UI, `make test`, correcciones de BOM/UTF-8/backslash/XSS/CSS y generación de `carlos-gif.gif`. | `src/Parser.h`, `src/Parser.cpp`, `src/Lexer.cpp`, `src/Token.h`, `src/SymbolTable.*`, `src/main.cpp`, `Makefile`, `README.md`, `ui/*`, `tests/sintactico/*`, `carlos-gif.gif`, `AGENTS.md` |
| 2026-11-12 | 20:44:13 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Verificación final: compilación con `-Wall -Wextra`, `make test` (4 válidos aceptados, 5 inválidos rechazados), validación de JSON y del GIF (`368×368`, 6 frames, 1.38 s, loop). Se actualiza el estado del backlog. | `AGENTS.md`, `README.md`, `carlos-gif.gif` |
| 2026-11-12 | 20:44:58 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Ajuste final de `output/tokens.txt`: se eliminó el espacio final de la secuencia de tokens. Recompilación y verificación con `git diff --check`. | `src/main.cpp`, `AGENTS.md` |
| 2026-11-12 | 20:45:30 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Reejecución final de `make test` (exit 0) y del caso válido `valido_minimo.lp` (exit 0); se regeneraron los archivos de `output/`. | `output/*.txt`, `AGENTS.md` |
| 2026-11-12 | 20:49:15 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Se copió el GIF a `ui/carlos-gif.gif` y se incrustó en la esquina inferior derecha de la interfaz con posición fija, borde, sombra y bucle infinito. Se validaron HTML/JS y `make test`. | `ui/index.html`, `ui/style.css`, `ui/carlos-gif.gif`, `README.md`, `AGENTS.md` |
| 2026-11-12 | 20:58:05 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Rediseño completo de la paleta de la UI: fondo azul profundo, superficies elevadas, texto de alto contraste, acentos turquesa, colores específicos para tokens, estados, tablas, botones, selector, scrollbars y GIF. Se validaron HTML/JS y se generaron capturas con Firefox headless. | `ui/style.css`, `AGENTS.md` |
| 2026-11-12 | 21:02:13 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Creación de `actualizacion.md` con la documentación técnica completa del Entregable 1: alcance, arquitectura, cambios en lexer/parser, integración, pruebas, compilación, limitaciones y pendientes. | `actualizacion.md`, `AGENTS.md` |
| 2026-11-12 | 21:39:15 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Se agregó numeración de líneas al editor: gutter sincronizado con el scroll, actualización al escribir/pegar/cargar muestras, sin ajuste de línea y alineación con la fuente del editor. Se validaron HTML/JS y se generaron capturas con Firefox headless. | `ui/index.html`, `ui/app.js`, `ui/style.css`, `README.md`, `AGENTS.md` |
| 2026-11-13 | 09:05:46 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Lectura/verificación sin cambios. Se revisaron `src/Token.h`, `src/Lexer.*`, `src/SymbolTable.*`, `src/Parser.*`, `src/main.cpp`, `Makefile`, `ui/*`, `README.md` y los casos de `tests/` para elaborar un informe detallado de variables y funciones esenciales. No se compiló ni se reejecutaron pruebas en esta sesión; los resultados citados son los registrados en este archivo. | — |
| 2026-11-21 | 20:13:31 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Implementación del Entregable 2: AST con nodos/roles y serialización; comandos `scanf`, `println`, `if/else`, `while`, `return expr;`, `func` como comando; recuperación de errores y mensajes específicos; salida `ast.txt`/`ast.json`; pestaña AST en la GUI; pruebas E2 y `make test-ast`; README e informe técnico. Verificado con `make clean && make`, `make test` y `make test-ast`. | `src/AST.h`, `src/AST.cpp`, `src/Parser.h`, `src/Parser.cpp`, `src/Token.h`, `src/main.cpp`, `ui/index.html`, `ui/app.js`, `ui/style.css`, `Makefile`, `.gitignore`, `tests/e2/*`, `README.md`, `informe_entregable2.md`, `actualizacion.md`, `AGENTS.md` |
| 2026-11-21 | 20:29:14 | -05 | DeepSeek V4.1 Flash 1017 (`opencode-go` / `deepseek-v4.1-flash`) | Actualización del `README.md`: estructura real de `output/` y `tests/e2/`, diagrama de arquitectura con AST, comandos `make test`/`make test-ast`, ejemplos CLI de E2, pestaña AST, cobertura de la gramática, extensiones de compatibilidad, asociatividad del AST y limitaciones conocidas. | `README.md`, `AGENTS.md` |
| 2026-12-14 | 20:25:36 | -05 | Gemini 4 Neon | Lectura/verificación sin cambios. Auditoría completa del estado actual (léxico, sintáctico, AST, tabla de símbolos, UI y pruebas) frente a los requisitos del analizador semántico del examen final. | `AGENTS.md` |
| 2026-12-14 | 20:41:19 | -0500 | Gemini 4 Neon | Iteración 1 (Analizador Semántico - ajustes previos): agregados literales `true`/`false` (`BOOL_LIT`) y de carácter `'a'` (`CHAR_LIT`) en lexer/parser, soporte de `return;` vacío para funciones `void`, dimensiones postfijas en `parseListaId()` (`int a[5], b[10];`), y traslado de `return_sin_expresion.lp` a `tests/e2/validos/return_vacio.lp`. Verificado con `make clean && make` (0 warnings), `make test`, `make test-ast` y pruebas CLI. | `src/Token.h`, `src/Lexer.cpp`, `src/Parser.cpp`, `tests/e2/validos/return_vacio.lp`, `AGENTS.md` |
| 2026-12-14 | 20:43:10 | -0500 | Gemini 4 Neon | Iteración 2 (Tabla de Símbolos Semántica): agregados `SymbolEntry` (6 campos: Nombre, Tipo, Ancho, Offset, Contexto, Categoría + `line`/`paramTypes`) y `SemanticSymbolTable` (`addTS`, `existsInContext`, `lookup`, `lookupInContext`, `lookupFunction`, `exportSemanticToFile`, `to_semantic_json`) en `src/SymbolTable.*`, preservando intacta `SymbolTable` léxica. Verificado con `make clean && make` (0 warnings), `make test`, `make test-ast` y prueba unitaria de `SemanticSymbolTable`. | `src/SymbolTable.h`, `src/SymbolTable.cpp`, `AGENTS.md` |
| 2026-12-14 | 20:44:45 | -0500 | Gemini 4 Neon | Iteración 3 (Base de `SemanticAnalyzer`): creados `src/SemanticAnalyzer.h` y `src/SemanticAnalyzer.cpp` con `TypeInfo`, `SemanticError`, `SemanticResult`, cálculo de anchos fijos (char=1, boolean=1, int=4, float=8, void=0), arreglos 1D/multidimensionales (`array(N, T)` y `N * width`, prefijos y postfijos) y reglas de compatibilidad (`isAssignable`, `isComparable`, `promoteNumeric`, `arrayElementType`). Verificado con `make` (0 warnings), `make test` y prueba unitaria. | `src/SemanticAnalyzer.h`, `src/SemanticAnalyzer.cpp`, `AGENTS.md` |
| 2026-12-14 | 20:46:46 | -0500 | Gemini 4 Neon | Iteración 4 (Declaraciones, ámbitos, offsets y regla S2): implementado recorrido de `Program`, `Function` (`context = id`, `offset = 0`), `Param`, `Main` (`context = "main"`, `offset = 0`), `Block` (incluyendo bloques en `if`/`while`) y `VarDecl`/`Declarator` con `addTS` + `offset += width`, validación de dimensiones positivas y detección de redeclaraciones (S2) en funciones, parámetros y variables. Verificado con `make` (0 warnings), `make test` y prueba unitaria. | `src/SemanticAnalyzer.h`, `src/SemanticAnalyzer.cpp`, `AGENTS.md` |
| 2026-12-14 | 20:48:35 | -0500 | Gemini 4 Neon | Iteración 5 (Reglas S1 y S8): implementada validación de identificadores declarados en ámbito visible (expresiones, asignaciones, `scanf`, `println`, índices) y validación de indexación de arreglos (`index` de tipo `int` y base `array(...)`, incluyendo multidimensionales). Verificado con `make` (0 warnings), `make test` y prueba unitaria S1/S8. | `src/SemanticAnalyzer.h`, `src/SemanticAnalyzer.cpp`, `AGENTS.md` |
| 2026-12-14 | 20:49:59 | -0500 | Gemini 4 Neon | Iteración 6 (Reglas S4, S5 y S6): implementada inferencia y validación de expresiones unarias/binarias aritméticas (`+`, `-`, `*`, `/` con promoción `int`+`float`->`float`, `%` solo enteros), lógicas (`&&`, `||`, `!` con `boolean`->`boolean`) y relacionales (`<`, `<=`, `>`, `>=`, `==`, `!=` -> `boolean`). Verificado con `make` (0 warnings), `make test` y prueba unitaria S4/S5/S6. | `src/SemanticAnalyzer.h`, `src/SemanticAnalyzer.cpp`, `AGENTS.md` |
| 2026-12-14 | 20:51:29 | -0500 | Gemini 4 Neon | Iteración 7 (Reglas S3, S7, S9 y S10): implementada validación de asignaciones (`int -> float` ok, `float -> int`/`texto -> int`/`void` rechazados), condiciones `boolean` en `if`/`while`, llamadas `func` (existencia, aridad y tipos de argumentos) y `return` (compatibilidad con tipo de retorno y rechazo de expresión en `void`), con recuperación para reportar múltiples errores. Verificado con `make` (0 warnings), `make test` y prueba unitaria (11 errores reportados). | `src/SemanticAnalyzer.h`, `src/SemanticAnalyzer.cpp`, `AGENTS.md` |
| 2026-12-14 | 20:53:24 | -0500 | Gemini 4 Neon | Iteración 8 (Integración en `src/main.cpp`): conectado pipeline Lexer -> Parser/AST -> SemanticAnalyzer; exportación de `output/tabla_simbolos.txt` (6 campos), `output/errores_semanticos.txt` y `output/resultado_semantico.txt`; salida CLI con errores semánticos, resultado global y código de salida; JSON IPC ampliado con `"semantic"` y `"semanticSymbols"`; actualizados `return <expr>;` en funciones `void` de `tests/e2/validos/*.lp` a `return;` para cumplir S10. Verificado con `make clean && make` (0 warnings), `make test`, `make test-ast` y pruebas CLI válido/inválido. | `src/main.cpp`, `tests/e2/validos/*.lp`, `AGENTS.md` |
| 2026-12-14 | 20:56:30 | -0500 | Gemini 4 Neon | Iteración 9 (GUI semántica): actualizados `ui/index.html`, `ui/app.js` y `ui/style.css` con Tabla de Símbolos de 6 columnas (`Nombre`, `Tipo`, `Ancho`, `Offset`, `Contexto`, `Categoría`, con respaldo léxico si semántico no se ejecuta), nueva pestaña **Semántico** (banner `PROGRAMA SEMÁNTICAMENTE VÁLIDO`/`INVÁLIDO`/`NO EJECUTADO`, contador y tabla de errores), estilos de categorías y resaltado `BOOL_LIT`/`CHAR_LIT`, y ejemplos semánticos en el desplegable (`sem_valid`, `sem_invalid_s1_s3`, `sem_invalid_expr_ctrl`) más ajuste `return;` en muestras E2. Validado con `node --check ui/app.js`. | `ui/index.html`, `ui/app.js`, `ui/style.css`, `AGENTS.md` |
| 2026-12-14 | 20:59:31 | -0500 | Gemini 4 Neon | Iteración 10 (Suite de pruebas semánticas + Makefile): creados 6 casos válidos en `tests/semantico/validos/` (declaración/asignación, arreglos 1D/2D y offsets, funciones/llamadas, conversión `int->float`, expresiones/control e integral) y 14 casos inválidos en `tests/semantico/invalidos/` (4 ejemplos del documento + S3-S10 + múltiples errores); añadido target `test-semantic` en `Makefile` validando estado global, errores y cabecera de 6 columnas de TS. Verificado con `make test`, `make test-ast` y `make test-semantic` (exit 0). | `tests/semantico/validos/*.lp`, `tests/semantico/invalidos/*.lp`, `Makefile`, `AGENTS.md` |
| 2026-12-14 | 21:01:17 | -0500 | Gemini 4 Neon | Iteración 11 (`README.md`): actualizado `README.md` con arquitectura integral de las 3 fases (léxico, sintáctico/AST y semántico + diagrama Mermaid), tabla de símbolos de 6 campos, reglas 3.1-3.6 (tamaños fijos, arreglos, contextos y offsets) y S1-S10, literales `BOOL_LIT`/`CHAR_LIT`, instalación, compilación, pruebas (`make test`, `make test-ast`, `make test-semantic`), uso GUI/CLI y reportes de `output/`. | `README.md`, `AGENTS.md` |
| 2026-12-14 | 21:02:03 | -0500 | Gemini 4 Neon | Iteración 12 (`informe_final.md`): redactado el informe técnico final integral cubriendo las 3 fases (léxico, sintáctico/AST y semántico: atributos `type`, `width`, `context`, `offset`, `lexval`, estructura de TS de 6 campos, reglas 3.1-3.6 y S1-S10, GUI y suites de prueba) con evidencias reales ejecutadas vía `./lexlp` sobre `tests/semantico/`. | `informe_final.md`, `AGENTS.md` |

**Plantilla para nuevas entradas:**

```markdown
| YYYY-MM-DD | HH:MM:SS | Zona | Modelo (`provider/model-id`) | Acción realizada y resultado | archivos afectados |
```

Si solo se leyó el archivo y no hubo cambios:

```markdown
| YYYY-MM-DD | HH:MM:SS | Zona | Modelo (`provider/model-id`) | Lectura/verificación sin cambios. | — |
```


| 2026-12-15 | 07:34:30 | -0500 | OpenAI/GPT-6 | Lectura y revisión de bran. Resolución de conflictos en Lexer, Token, main y ui/index.html. CLI sin GTK, tamaños y offsets comprobados en SemanticAnalyzer y SymbolTable. Cuatro casos nuevos, verificador, README, informe y guía en doc. | 56 programas verificados en Windows. |
| 2026-12-15 | 09:22:36 | -0500 | Gemini 4 Neon | Auditoría de todas las ramas (`origin/bran`, `origin/carlos`, `origin/diego`, `brand`). Merge limpio de `origin/bran` en `main` (`--no-ff`); descartadas `origin/carlos` (regresión a Fase 1), `origin/diego` (ya en `main`) y `brand` (obsoleta). Verificado en Linux con `make clean && make` (0 warnings), `make test`, `make test-ast`, `make test-semantic`, `python3 tests/verificar.py ./lexlp` (56 programas) y `node --check ui/app.js`, y push a `origin/main`. | `AGENTS.md`, merge `origin/bran` -> `main` |
