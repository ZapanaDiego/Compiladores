# LexLP Studio — Analizador Léxico, Sintáctico y Semántico (Lenguaje LP)

[![Lenguaje](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![GUI](https://img.shields.io/badge/GUI-GTK%203%20%2B%20WebKit2GTK-green.svg)](https://www.gtk.org/)
[![Frontend](https://img.shields.io/badge/Frontend-HTML5%20%2F%20CSS3%20%2F%20JS-orange.svg)](https://developer.mozilla.org/)

**LexLP Studio** implementa el *front-end* completo del compilador (Fases 1, 2 y 3: **Análisis Léxico**, **Análisis Sintáctico + AST** y **Análisis Semántico + Tabla de Símbolos**) para el lenguaje de programación **LP**.

El proyecto combina un **backend en C++17** conectado mediante un **puente IPC nativo (GTK 3 + WebKit2GTK)** a una **interfaz gráfica interactiva (UI)** en HTML/CSS/JS, junto con un **modo CLI** orientado a pruebas automatizadas y evaluación por terminal.

---

## 🚀 Características Principales

* **Fase 1 — Analizador Léxico (`src/Lexer.*`):**
  * Reconocimiento por prefijo más largo (*Maximal Munch*) con *lookahead* para operadores de 1 y 2 caracteres (`=`, `==`, `!`, `!=`, `<`, `<=`, `>`, `>=`, `&&`, `||`, `/`, `//`).
  * Literales numéricos (`NUM_INT`, `NUM_DEC`), cadenas (`TEXTO`, normalizando comillas tipográficas UTF-8 `“ ”`), booleanos (`BOOL_LIT`: `true`/`false`) y caracteres (`CHAR_LIT`: `'a'`, escapes `\n`, `\t`, `\'`, `\\`).
  * Consolidación de errores léxicos sin falsos positivos (`1.2.3`, `42.`, `123abc`, `@var`, `$precio`, cadenas o caracteres sin cerrar).
  * Tabla léxica de identificadores en $O(1)$ con salida `<ID, pos>`.
* **Fase 2 — Analizador Sintáctico y AST (`src/Parser.*`, `src/AST.*`):**
  * Parser por descenso recursivo predictivo que consume directamente los tokens del lexer.
  * Cobertura completa de la gramática de LP: funciones, parámetros, `main`, bloques, declaraciones (arreglos prefijos `int[3][4] m` y postfijos `int m[3][4]`), asignaciones, expresiones con precedencia, `scanf`, `println`, `if/else`, `while`, `func` y `return` (con o sin expresión).
  * Recuperación de errores sintácticos y construcción del **AST** exportado a `output/ast.txt` y `output/ast.json`.
* **Fase 3 — Analizador Semántico y Tabla de Símbolos (`src/SemanticAnalyzer.*`, `src/SymbolTable.*`):**
  * Tabla de símbolos semántica de **6 campos**: `Nombre`, `Tipo`, `Ancho`, `Offset`, `Contexto` y `Categoría`.
  * Tamaños fijos independientes de arquitectura (`char=1`, `boolean=1`, `int=4`, `float=8`, `void=0`) y construcción recursiva de arreglos multidimensionales `array(N, T)` con `width = N * width(T)`.
  * Ámbitos independientes por función (`context = id`) y programa principal (`context = "main"`), reiniciando `offset = 0` en cada función.
  * Validación de las reglas **S1–S10** con recuperación para reportar múltiples errores en una sola pasada y promoción implícita `int -> float` (rechazando `float -> int` y `texto -> int`).
* **Doble Modo de Ejecución (GUI y CLI):**
  * **GUI:** Editor con numeración de líneas, selector de pruebas (léxicas, E1, E2 y semánticas) y 6 pestañas: **Tokens**, **Tabla de Símbolos (6 columnas)**, **Errores Léxicos**, **Sintáctico**, **AST** y **Semántico**.
  * **CLI:** `./lexlp archivo.lp` con exportación automática en `output/` y código de salida determinista.

---

## 📁 Estructura del Proyecto

```text
.
├── Makefile                    # Compilación C++17 + GTK3 + WebKit2GTK y suites de prueba
├── README.md                   # Documentación general del proyecto
├── AGENTS.md                   # Bitácora técnica y reglas para agentes
├── actualizacion.md            # Documentación histórica del Entregable 1
├── informe_entregable2.md      # Informe técnico del Entregable 2 (Parser y AST)
├── informe_final.md            # Informe técnico final integral (Léxico, Sintáctico y Semántico)
├── lexlp                       # Binario ejecutable compilado (generado)
├── output/                     # Reportes generados tras cada ejecución (no versionar)
│   ├── tokens.txt              # Secuencia lineal de tokens (<TIPO>, <ID, pos>)
│   ├── tabla_simbolos.txt      # Tabla de símbolos semántica de 6 campos (o respaldo léxico)
│   ├── errores.txt             # Errores léxicos
│   ├── errores_sintacticos.txt # Errores sintácticos
│   ├── resultado_sintactico.txt# ACEPTADO / RECHAZADO / NO EJECUTADO
│   ├── ast.txt                 # AST en texto con roles
│   ├── ast.json                # AST en JSON para la GUI
│   ├── errores_semanticos.txt  # Errores semánticos (Línea, Tipo, Símbolo, Descripción)
│   └── resultado_semantico.txt # PROGRAMA SEMÁNTICAMENTE VÁLIDO / INVÁLIDO / NO EJECUTADO
├── src/                        # Motor del compilador en C++17
│   ├── Lexer.h / .cpp          # Escáner léxico
│   ├── Parser.h / .cpp         # Parser por descenso recursivo
│   ├── AST.h / .cpp            # Nodos AST y serialización texto/JSON
│   ├── SemanticAnalyzer.h/.cpp # Analizador semántico (tipos, anchos, offsets, S1-S10)
│   ├── SymbolTable.h / .cpp    # SymbolTable (léxica) y SemanticSymbolTable (6 campos)
│   ├── Token.h / .cpp          # Token, TokenType y LexerError
│   └── main.cpp                # Pipeline completo, CLI, exportación y ventana GTK/WebKit
├── tests/                      # Suites de prueba en lenguaje LP
│   ├── prueba_*.lp             # Pruebas léxicas históricas
│   ├── sintactico/             # Casos válidos e inválidos (Entregable 1)
│   ├── e2/                     # Casos válidos e inválidos (Entregable 2)
│   └── semantico/              # Casos válidos (6) e inválidos (14) del analizador semántico
└── ui/                         # Frontend de la GUI
    ├── index.html              # Vista con editor y 6 pestañas de resultados
    ├── app.js                  # Puente IPC, muestras y renderizado DOM seguro
    ├── style.css               # Tema oscuro tipo IDE
    └── carlos-gif.gif          # GIF decorativo en la esquina inferior derecha
```

---

## ⚙️ Arquitectura y Flujo del Compilador

```mermaid
flowchart TD
    subgraph UI ["Frontend (ui/)"]
        EDITOR["Editor de Código Fuente"]
        SELECTOR["Desplegable de Pruebas (.lp)"]
        TABS["Pestañas: Tokens | Tabla de Símbolos (6 campos) | Errores | Sintáctico | AST | Semántico"]
        JS["app.js (Bridge IPC)"]

        SELECTOR -->|Carga prueba| EDITOR
        EDITOR -->|postMessage 'ipc'| JS
        JS -->|Renderiza DOM| TABS
    end

    subgraph Backend ["Backend C++17 (src/)"]
        MAIN["main.cpp (CLI / GTK + WebKit2GTK)"]
        LEXER["Lexer::analyze()"]
        LEXSYM["SymbolTable (léxica)"]
        PARSER["Parser::parse()"]
        AST["AST"]
        SEM["SemanticAnalyzer::analyze()"]
        SEMSYM["SemanticSymbolTable (6 campos)"]

        MAIN --> LEXER
        LEXER --> LEXSYM
        LEXER --> PARSER
        PARSER --> AST
        AST --> SEM
        SEM --> SEMSYM
    end

    subgraph Output ["Reportes en Disco (output/)"]
        TOK["tokens.txt"]
        SYM["tabla_simbolos.txt"]
        ERR["errores.txt"]
        ESYN["errores_sintacticos.txt"]
        RSYN["resultado_sintactico.txt"]
        ASTF["ast.txt / ast.json"]
        ESEM["errores_semanticos.txt"]
        RSEM["resultado_semantico.txt"]
    end

    JS -- "Código fuente LP" --> MAIN
    MAIN -- "JSON (tokens, symbols, errors, syntax, ast, semantic, semanticSymbols)" --> JS
    MAIN --> TOK
    MAIN --> SYM
    MAIN --> ERR
    MAIN --> ESYN
    MAIN --> RSYN
    MAIN --> ASTF
    MAIN --> ESEM
    MAIN --> RSEM
```

---

## 📜 Fase 1: Especificación Léxica

| Expresión Regular | Token | Salida | Categoría |
| :--- | :---: | :---: | :--- |
| `NUM_INT = [0-9]+` | `NUM_INT` | `<NUM_INT>` | Entero |
| `NUM_DEC = [0-9]+\.[0-9]+` | `NUM_DEC` | `<NUM_DEC>` | Decimal |
| `BOOL_LIT = true \| false` | `BOOL_LIT` | `<BOOL_LIT>` | Constante booleana |
| `CHAR_LIT = '(\\. \| [^'\\\n])'` | `CHAR_LIT` | `<CHAR_LIT>` | Constante de carácter |
| `TEXTO = ".*"` o `“.*”` | `TEXTO` | `<TEXTO>` | Constante de texto |
| `ID = [a-zA-Z_][a-zA-Z0-9_]*` | `ID` | `<ID, pos>` | Identificador |
| `int`, `float`, `char`, `boolean`, `void` | `INT`, `FLOAT`, ... | `<TIPO>` | Tipos de dato |
| `if`, `else`, `while`, `for` | `IF`, `ELSE`, ... | `<PALABRA>` | Control de flujo |
| `scanf`, `println`, `main`, `return`, `func` | `SCANF`, ... | `<PALABRA>` | E/S, principal y funciones |
| `//.*\n` | *(Ignorado)* | — | Comentario de línea |
| `=`, `+`, `-`, `*`, `/`, `%`, `&&`, `\|\|`, `!` | Operadores | `<=>`, `<+>`, ... | Operadores |
| `COMP = > \| >= \| < \| <= \| != \| ==` | `COMP` | `<COMP>` | Relacionales |
| `(`, `)`, `[`, `]`, `{`, `}`, `,`, `;` | Delimitadores | `<(>`, `<;>`, ... | Símbolos especiales |

---

## 🧩 Fase 2: Analizador Sintáctico y AST

El parser (`src/Parser.*`) utiliza **descenso recursivo predictivo** sobre el flujo de tokens:

- **Gramática cubierta:** `PROGRAMA`, `LISTA_FUNCIONES`, `DECLARACION_FUNCION`, `PARAMETROS`, `PRINCIPAL`, `BLOQUE`, `LISTA_VARIABLES`, `LISTA_ID`, `ASIGNACION`, `COMPLEMENTO`, `FUNCION`, `LECTURA` (`scanf`), `ESCRITURA` (`println`), `SELECCION` (`if`/`else`), `MIENTRAS` (`while`), `RETORNO` (`return [EXPRESION];`) y jerarquía completa de expresiones.
- **Extensiones de compatibilidad:** `void` opcional en `main()`, dimensiones prefijas (`int[3][4] m;`) y postfijas (`int m[3][4];`, incluyendo listas `int a[5], b[10];` y parámetros), asignación a arreglos (`datos[i] = ...;`), `;` opcional tras `func` como comando y `return;` vacío para funciones `void`.
- **AST (`src/AST.*`):** nodos tipados (`Program`, `Function`, `Main`, `Block`, `VarDecl`, `Declarator`, `Type`, `Dimension`, `Param`, `Assign`, `Read`, `Write`, `If`, `While`, `Return`, `Call`, `Binary`, `Unary`, `Literal`, `Identifier`, `Index`) con roles semánticos (`condition`, `then`, `else`, `body`, `left`, `right`, etc.) y asociatividad por la izquierda en operadores binarios.

---

## 🧠 Fase 3: Analizador Semántico y Tabla de Símbolos

El analizador semántico (`src/SemanticAnalyzer.*`) se ejecuta únicamente cuando las fases léxica y sintáctica concluyen sin errores; en caso contrario reporta `ANÁLISIS SEMÁNTICO NO EJECUTADO`.

### Atributos Semánticos y Reglas 3.1 – 3.6

- **Atributos manejados:** `type` (tipo de dato), `width` (ancho en bytes), `context` (ámbito: `"global"`, nombre de función o `"main"`), `offset` (desplazamiento relativo acumulado por ámbito) y `lexval` (nombre/lexema).
- **3.1 / 3.2 — Contextos y desplazamiento (`offset`):**
  - Las funciones se registran en `"global"` (`width = 0`, `offset = 0`, `category = "funcion"`).
  - Cada función establece `context = id` y reinicia `offset = 0`; `main` establece `context = "main"` y reinicia `offset = 0`.
- **3.3 — Tamaños fijos de tipos básicos (sin depender de `sizeof`):**

  | Tipo | Ancho (`width`) |
  | :--- | :---: |
  | `char` | `1` byte |
  | `boolean` | `1` byte |
  | `int` | `4` bytes |
  | `float` | `8` bytes |
  | `void` | `0` bytes |

- **3.4 — Arreglos unidimensionales y multidimensionales:**
  - Construcción recursiva de derecha a izquierda: `int[3][4]` o `int m[3][4]` genera `type = array(3, array(4, int))` y `width = 3 * (4 * 4) = 48` bytes.
- **3.5 / 3.6 — Declaración e inserción en Tabla de Símbolos (`addTS`):**
  - Cada parámetro o variable declarada se valida contra duplicados en su contexto, se inserta con el `offset` actual y actualiza `offset = offset + width`.

### Tabla de Símbolos Semántica (6 Campos)

| Campo | Descripción | Ejemplo |
| :--- | :--- | :--- |
| `Nombre` | Identificador del símbolo | `matriz` |
| `Tipo` | Tipo básico o `array(N, T)` | `array(3, array(4, int))` |
| `Ancho` | Tamaño en bytes | `48` |
| `Offset` | Desplazamiento dentro de su contexto | `0` |
| `Contexto` | `"global"`, nombre de función o `"main"` | `main` |
| `Categoría` | `funcion`, `parametro` o `variable` | `variable` |

### Reglas de Validación Semántica (S1 – S10)

| Regla | Descripción | Comportamiento implementado |
| :---: | :--- | :--- |
| **S1** | Declaración previa de identificadores | Todo identificador usado en expresiones, asignaciones, `scanf`, `println` e índices debe existir en el contexto visible. |
| **S2** | Unicidad en el mismo contexto | Rechaza funciones duplicadas en `"global"`, parámetros duplicados, variables redeclaradas y colisiones parámetro/variable en el mismo ámbito. |
| **S3** | Compatibilidad de tipos en asignaciones | Permite tipos iguales y promoción `int -> float`. Rechaza `float -> int`, `texto -> int` y asignaciones de `void`. |
| **S4** | Expresiones aritméticas | `+`, `-`, `*`, `/` requieren operandos numéricos (`int`/`float`) con promoción a `float`; `%` exige ambos `int`. |
| **S5** | Expresiones lógicas | `&&`, `||` y `!` requieren operandos `boolean` y retornan `boolean`. |
| **S6** | Expresiones relacionales | `<`, `<=`, `>`, `>=`, `==`, `!=` exigen tipos comparables (`int`/`float` entre sí) y retornan `boolean`. |
| **S7** | Condiciones de control | Las condiciones de `if` y `while` deben evaluarse estrictamente a tipo `boolean`. |
| **S8** | Indexación de arreglos | El índice debe ser `int` y la expresión base debe ser `array(...)`; soporta arreglos multidimensionales y detecta sobre-indexación. |
| **S9** | Llamadas a funciones (`func`) | Verifica que la función exista, que la cantidad de argumentos coincida y que cada argumento sea asignable al tipo del parámetro (`int -> float` permitido). |
| **S10** | Sentencia `return` | En funciones `void` solo se permite `return;` vacío; en funciones con tipo se exige expresión compatible con el tipo de retorno. |

---

## 🛠️ Instalación y Compilación

### Prerrequisitos (Linux)

Compilador con **C++17** (`g++`), `make`, `pkg-config`, **GTK+ 3** y **WebKit2GTK 4.1**:

```bash
# Ubuntu / Debian / Linux Mint
sudo apt update
sudo apt install build-essential pkg-config libgtk-3-dev libwebkit2gtk-4.1-dev

# Arch Linux / Manjaro
sudo pacman -S base-devel pkgconf gtk3 webkit2gtk-4.1

# Fedora / RHEL
sudo dnf install gcc-c++ make pkgconfig gtk3-devel webkit2gtk4.1-devel
```

### Compilación y Pruebas Automatizadas

```bash
# Compilar
make

# Recompilar desde cero
make clean && make

# Ejecutar pruebas sintácticas + semánticas de E1 y E2
make test

# Verificar generación y validez JSON del AST
make test-ast

# Ejecutar suite completa del analizador semántico (6 válidos + 14 inválidos)
make test-semantic
```

---

## 🚀 Uso del Programa

### 1. Modo Gráfico (GUI)

```bash
./lexlp
```

1. Selecciona una prueba en el desplegable superior (incluye muestras de **Semántico válido**, **Semántico inválido S1-S3** y **Semántico inválido S4-S10**).
2. Edita o escribe código LP en el editor con numeración de líneas y contador `L: línea | C: columna`.
3. Presiona **▶ Analizar Código** y explora las 6 pestañas:
   - **Tokens:** secuencia coloreada `<TIPO>` y `<ID, pos>`.
   - **Tabla de Símbolos:** tabla de 6 columnas (`Nombre`, `Tipo`, `Ancho`, `Offset`, `Contexto`, `Categoría`).
   - **Errores Léxicos:** línea, columna, lexema y estado `ERROR_LEXICO`.
   - **Sintáctico:** estado global y tabla de errores del parser.
   - **AST:** árbol jerárquico expandible/colapsable.
   - **Semántico:** banner (`PROGRAMA SEMÁNTICAMENTE VÁLIDO` / `INVÁLIDO` / `ANÁLISIS SEMÁNTICO NO EJECUTADO`), contador y tabla detallada de errores.

### 2. Modo Consola (CLI)

```bash
# Pruebas semánticas válidas
./lexlp tests/semantico/validos/02_arreglos_offsets.lp
./lexlp tests/semantico/validos/06_integral_semantico.lp

# Pruebas semánticas inválidas (reglas S1-S10)
./lexlp tests/semantico/invalidos/ej1_no_declarada.lp
./lexlp tests/semantico/invalidos/ej3_incompatibilidad_tipos.lp
./lexlp tests/semantico/invalidos/multiples_errores.lp

# Pruebas E1 y E2
./lexlp tests/sintactico/valido_minimo.lp
./lexlp tests/e2/validos/integral.lp
```

**Códigos de salida CLI:**

| Código | Significado |
| :---: | :--- |
| `0` | Programa aceptado léxica, sintáctica y semánticamente |
| `1` | Errores léxicos, sintácticos o semánticos, o error de lectura/escritura |
| `2` | Uso incorrecto de argumentos |

---

## 📄 Archivos de Salida Generados (`output/`)

Cada ejecución (CLI o GUI) actualiza:

1. `output/tokens.txt` — Secuencia de tokens (`<VOID> <MAIN> <(> <)> ...`).
2. `output/tabla_simbolos.txt` — Tabla semántica de 6 columnas separadas por tabulador:
   ```text
   Nombre	Tipo	Ancho	Offset	Contexto	Categoría
   matriz	array(3, array(4, int))	48	0	main	variable
   vector	array(5, float)	40	48	main	variable
   ```
3. `output/errores.txt` — Errores léxicos (`Línea	Columna	Lexema	Resultado`).
4. `output/errores_sintacticos.txt` — Errores del parser (`Línea	Columna	Encontrado	Esperado	Mensaje`).
5. `output/resultado_sintactico.txt` — `ACEPTADO`, `RECHAZADO` o `NO EJECUTADO`.
6. `output/ast.txt` y `output/ast.json` — AST en texto y JSON.
7. `output/errores_semanticos.txt` — Errores semánticos (`Línea	Tipo	Símbolo	Descripción`).
8. `output/resultado_semantico.txt` — `PROGRAMA SEMÁNTICAMENTE VÁLIDO`, `PROGRAMA SEMÁNTICAMENTE INVÁLIDO` o `ANÁLISIS SEMÁNTICO NO EJECUTADO`.

---

## ⚠️ Limitaciones Conocidas

- **Rutas relativas:** el binario debe ejecutarse desde la raíz del repositorio para cargar `ui/index.html` y escribir en `output/`.
- **Artefactos generados:** `output/*.txt`, `output/*.json`, `*.o`, `*.d` y `lexlp` son generados y no deben versionarse.
- **Pruebas léxicas históricas:** `tests/prueba_*.lp` contienen constructos fuera de la gramática de LP (como `for` o inicialización en declaración `int x = 10;`), pensados específicamente para validar la Fase 1 léxica.
- **`for` no pertenece a LP:** el parser lo rechaza con un mensaje explícito.
- **Sin generación de código intermedio/objeto:** el alcance actual cubre las tres fases del *front-end* (léxico, sintáctico/AST y semántico).
