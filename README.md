# LexLP Studio — Analizador Léxico, Sintáctico y Semántico (Lenguaje LP)

## Documentación y arranque rápido en Windows

[Informe técnico de 6 páginas](doc/Informe_LP.pdf) · [Guía de estudio de 13 páginas](doc/Guia_LP.pdf) · [Recorrido comentado](#recorrido-comentado)

La entrega integrada usa C++17. Para compilar en PowerShell instala GCC con g++ desde MSYS2 UCRT64 y agrega su carpeta bin al PATH. Para las pruebas instala Python 3.9 o posterior. Ejecuta desde la raíz del proyecto.

```powershell
g++ -std=c++17 -Wall -Wextra -DLEXLP_CLI_ONLY (Get-ChildItem src/*.cpp).FullName -o lexlp.exe
.\lexlp.exe tests/semantico/validos/06_integral_semantico.lp
python tests/verificar.py
```

En Linux también se puede compilar solo la consola con `g++ -std=c++17 -DLEXLP_CLI_ONLY src/*.cpp -o lexlp` y verificar con `python3 tests/verificar.py ./lexlp`. Para la interfaz gráfica consulta las instrucciones de GTK más abajo. El prototipo Rust corresponde a la etapa léxica.

El verificador ejecuta 56 programas en un directorio temporal. Las cuatro muestras antiguas en la raíz de tests documentan el comportamiento actual ante errores léxicos o sintácticos. Los 24 casos semánticos incluyen los límites de ancho y offset. Se usan enteros de 64 bits para ambos campos y dimensiones positivas representables en int.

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
│   └── semantico/              # Casos válidos (7) e inválidos (17) del analizador semántico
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

# Ejecutar suite completa del analizador semántico (7 válidos + 17 inválidos)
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

## Recorrido comentado

### El compilador de LP

> El proyecto analiza un archivo .lp y determina si sus símbolos, su estructura y sus tipos respetan las reglas de LP. El resultado incluye tokens, un árbol de sintaxis abstracta, una tabla de símbolos y diagnósticos. La fase final no ejecuta las instrucciones del programa.

#### Cómo se conectan los módulos

El punto de entrada común es execute_analysis_and_export en src/main.cpp, línea 52. La consola y la interfaz gráfica comparten el mismo análisis. La versión de consola puede compilarse sin GTK con LEXLP_CLI_ONLY.

|Módulo en src/|Responsabilidad y resultado|
|---|---|
|Lexer.cpp|Transforma texto en tokens con lexema, línea y columna.|
|Parser.cpp|Reconoce la gramática y construye el árbol si acepta la entrada.|
|AST.h y AST.cpp|Representan nodos e hijos por rol. Exportan texto y JSON.|
|SemanticAnalyzer.cpp|Recorre el árbol, infiere tipos y acumula errores.|
|SymbolTable.cpp|Registra identificadores léxicos y entradas semánticas.|
|main.cpp|Coordina las fases y guarda los informes en output/.|

#### El punto de control · src/main.cpp, líneas 55–69

```
LexerOutput output = Lexer::analyze(source_code, symTable);
if (output.errors.empty()) {
    parseResult = Parser::parse(output.tokens);
}
// Extracto de la segunda condición
if (output.errors.empty() && parseResult.accepted && parseResult.ast) {
    SemanticAnalyzer semanticAnalyzer;
    semanticResult = semanticAnalyzer.analyze(parseResult.ast);
}
```

Un error léxico detiene el análisis sintáctico. Si el parser rechaza el programa, el estado semántico queda como NO EJECUTADO. Si el árbol es válido, la fase semántica continúa después de los errores recuperables para ofrecer varios diagnósticos.

#### Alcance de la verificación

La revisión del 15 de diciembre de 2026 cubre la consola C++17 de la rama bran en Windows. Se comprobó la sintaxis de ui/app.js. La interfaz GTK y WebKit2GTK queda pendiente de demostración en Linux.

### Del texto al árbol sintáctico

> El ejemplo tests/semantico/validos/02_arreglos_offsets.lp permite seguir una misma declaración desde los caracteres de entrada hasta el cálculo de su tamaño.

#### Fase léxica · src/Lexer.cpp, línea 52

```
void main() {
    int[3][4] matriz;
    float vector[5];
```

El analizador reconoce palabras reservadas, identificadores, literales, operadores y delimitadores. La tabla léxica asigna una posición a cada nombre distinto. El archivo de tokens muestra la clase de cada número. El objeto Token también conserva su lexema para que el árbol pueda distinguir 3 de 4.

```
<VOID> <MAIN> <(> <)> <{> <INT> <[> <NUM_INT> <]> <[> <NUM_INT> <]>
<ID,0> <;> <FLOAT> <ID,1> <[> <NUM_INT> <]> <;>
```

#### Fase sintáctica · src/Parser.cpp, líneas 58 y 528

Parser::parse recibe la secuencia y parseBloque procesa declaraciones antes de los comandos. El descenso recursivo delega cada construcción en una función. La jerarquía de expresiones da prioridad a la multiplicación sobre la suma.

```
Program
  [main]
    Main main
      [body]
        Block
          [declaration]
            VarDecl int
              [type]
                Type int
                  [dimension]
                    Dimension 3 (num_int)
                  [dimension]
                    Dimension 4 (num_int)
```

#### Qué conserva el AST

El extracto de output/ast.txt muestra dos dimensiones bajo Type. En src/AST.h, ASTNode conserva kind, value, valueType, token y children. Cada ASTChild identifica el papel del hijo. Así, el semántico puede buscar el tipo y el declarador sin volver a interpretar los corchetes. La versión estructurada se guarda en output/ast.json.

### La tabla de símbolos

> La posición de un nombre en la lista léxica y su desplazamiento en memoria tienen significados distintos. La tabla semántica calcula el segundo cuando conoce la declaración y su contexto.

#### Los cinco atributos del esquema

|Atributo|Representación y uso en C++|
|---|---|
|lexval|El lexema pasa al valor del nodo y al nombre del símbolo.|
|type|TypeInfo.type guarda el tipo base o compuesto del objeto.|
|width|TypeInfo.width mide el espacio que ocupa el objeto.|
|context|currentContext_ identifica la función activa o main.|
|offset|currentOffset_ señala la siguiente posición disponible.|

#### Inserción y búsqueda · src/SymbolTable.cpp, líneas 54 y 83

SemanticSymbolTable::addTS registra nombre, tipo, ancho, offset, contexto y categoría. También conserva la línea y los tipos de parámetros cuando corresponde. lookupInContext compara nombre y contexto. lookup busca primero en el contexto activo y después en global.

En src/SemanticAnalyzer.cpp, analyzeFunction inicia el offset en cero, incorpora los parámetros en orden y continúa con las variables locales. analyzeMain vuelve a cero. analyzeVarDecl comprueba duplicados antes de insertar cada identificador.

```
symbolTable_.addTS(varName, varInfo.type, varInfo.width, currentOffset_,
                   currentContext_, "variable", decl->token.line);
currentOffset_ += varInfo.width;
```

#### Evidencia · 02_arreglos_offsets.lp

|Nombre|Tipo|Ancho|Offset|Contexto|Categoría|
|---|---|---|---|---|---|
|matriz|array(3, array(4, int))|48|0|main|variable|
|vector|array(5, float)|40|48|main|variable|
|letras|array(2, char)|2|88|main|variable|
|i|int|4|90|main|variable|
|j|int|4|94|main|variable|

La matriz ocupa 3 × 4 × 4 = 48 bytes. El vector añade 5 × 8 = 40. Las dos letras consumen 2. Los enteros comienzan en 90 y 94. El siguiente offset es 98 porque LP suma anchos sin agregar relleno de alineación.

### Reglas semánticas S1 a S10

> SemanticAnalyzer::analyze, en src/SemanticAnalyzer.cpp, línea 761, registra primero las firmas globales. Después revisa las funciones aceptadas y finalmente main. Esta organización permite comprobar una llamada aunque la definición aparezca más adelante.

#### Qué comprueba cada regla

|Regla|Criterio y método principal|
|---|---|
|S1 · Visibilidad|analyzeIdentifier exige una declaración visible para cada uso.|
|S2 · Duplicados|analyzeVarDecl y analyzeFunction rechazan repetir un nombre en el mismo contexto.|
|S3 · Asignación|analyzeAssign permite tipos iguales y ampliar int a float. Rechaza reducir float a int.|
|S4 · Aritmética|analyzeBinary y analyzeUnary exigen números. Esta implementación reserva % para dos enteros.|
|S5 · Lógica|Los operadores de conjunción, disyunción y negación requieren boolean.|
|S6 · Comparación|isComparable admite operandos compatibles. El resultado es boolean.|
|S7 · Condición|analyzeIf y analyzeWhile exigen una condición boolean.|
|S8 · Índice|analyzeIndex exige una base de tipo arreglo y un índice int.|
|S9 · Llamada|analyzeCall verifica función, número de argumentos y tipo de cada posición.|
|S10 · Retorno|analyzeReturn contrasta el valor con el tipo de la función. En void se admite return sin expresión.|

#### Compatibilidad · src/SemanticAnalyzer.cpp, línea 152

```
if (targetType == valueType) {
    return true;
}
if (targetType == "float" && valueType == "int") {
    return true;
}
```

Si una expresión ya tiene tipo interno error, se evita emitir un segundo diagnóstico de incompatibilidad causado por el primero. El error original sigue registrado. La validez global depende de que la lista de errores esté vacía.

#### Tamaños definidos para LP

char y boolean ocupan 1 byte, int ocupa 4 y float ocupa 8. buildArrayType procesa las dimensiones de derecha a izquierda. La implementación comprueba el producto y la suma antes de actualizar el desplazamiento.

### Pruebas y diagnósticos

> En Windows se compilaron los archivos C++17 con g++ y las opciones -Wall y -Wextra. El verificador ejecutó cada programa de forma independiente y contrastó la fase alcanzada, la salida y los diagnósticos con las expectativas.

#### Resultados reproducibles · tests/verificar.py

|Conjunto|Casos|Resultado observado|
|---|---|---|
|sintactico|9|4 aceptados y 5 rechazados.|
|e2|19|8 aceptados y 11 rechazados.|
|semantico|24|7 válidos y 17 inválidos.|
|Raíz de tests|4|2 rechazos léxicos y 2 sintácticos en ejemplos previos.|
|Total|56|56 resultados coinciden con lo esperado.|

#### Cómo distinguir las fases

Los siguientes extractos de consola ilustran fallos distintos. Los archivos de cada ejecución se reemplazan al analizar el siguiente caso.

```
tests/prueba_errores.lp
Línea 5, columna 9 (léxico): Simbolo no reconocido ['@variableInvalida']

tests/e2/invalidos/falta_punto_coma.lp
Línea 4, columna 5 (sintáctico): Se esperaba ';'; se encontró 'edad'.

tests/semantico/invalidos/ej3_incompatibilidad_tipos.lp
Resultado sintáctico: ACEPTADO
Línea 6 [Incompatibilidad de tipos] (a): No se puede asignar un valor
de tipo 'float' a 'a' de tipo 'int'.
Resultado semántico: PROGRAMA SEMÁNTICAMENTE INVÁLIDO
```

#### Recuperación y límites

multiples_errores.lp produjo nueve diagnósticos en una pasada. El reporte errores_semanticos.txt identifica línea, tipo, símbolo y descripción. En 07_ancho_grande.lp, la matriz de 50 000 por 50 000 enteros ocupa 10 000 000 000 bytes. La variable siguiente recibe exactamente ese offset.

Las pruebas ancho_excesivo.lp, offset_excesivo.lp y dimension_excesiva.lp comprueban el rechazo de valores imposibles de representar. El análisis usa tamaños simbólicos y no reserva la memoria de esos arreglos.

### Ejecución y conclusiones

> Para reproducir el proyecto completo por consola en Windows se necesita g++ con C++17. El verificador requiere Python 3.9 o posterior. Los comandos se ejecutan en PowerShell desde la raíz del repositorio.

#### Compilación y prueba integral

```
g++ -std=c++17 -Wall -Wextra -DLEXLP_CLI_ONLY (Get-ChildItem src/*.cpp).FullName -o lexlp.exe
.\lexlp.exe tests/semantico/validos/06_integral_semantico.lp
python tests/verificar.py
```

La opción LEXLP_CLI_ONLY excluye las dependencias gráficas. La ruta de análisis sigue utilizando el mismo código C++. En Linux, el README incluye los paquetes GTK 3 y WebKit2GTK 4.1 necesarios para compilar la interfaz con make.

#### Salida de la prueba integral

```
Resultado sintáctico: ACEPTADO
AST guardado en output/ast.txt y output/ast.json
Resultado semántico: PROGRAMA SEMÁNTICAMENTE VÁLIDO
```

|Nombre|Tipo|Ancho|Offset|Contexto|Categoría|
|---|---|---|---|---|---|
|sumaTotal|int|4|0|calcularPromedio|parametro|
|cantidad|int|4|4|calcularPromedio|parametro|
|p|float|8|8|calcularPromedio|variable|
|aprobado|boolean|1|0|imprimirEstado|parametro|
|notas|array(3, int)|12|0|main|variable|
|promedio|float|8|20|main|variable|

#### Qué demuestra la ejecución

La selección de filas confirma que p sigue a los dos parámetros y que cada contexto comienza en cero. El ejemplo combina llamadas, retorno, arreglos, bucles y condiciones. El archivo resultado_semantico.txt ofrece el estado global. Los archivos de errores explican cada rechazo.

El conjunto ejecutado cubre los casos obligatorios de la diapositiva 14 y las reglas S1 a S10. La prueba verifica el análisis estático. Quedan fuera de esta etapa la ejecución de programas LP y la generación de código máquina.

#### Material de referencia

Especificaciones_Analizador_Semantico_LP.pptx, diapositivas 3 a 16. Reglas_Semanticas_LP.docx, apartados 3 a 8. Evidencias obtenidas con los archivos del directorio tests de bran.



### Un programa de principio a fin

> Lee el programa sin calcular el resultado. Intenta predecir el tipo de cada expresión y el offset de cada variable. Después compara tu respuesta con el recorrido de la parte inferior.

#### Caso de estudio · ejemplo comprobado por consola

```
main() {
    int a;
    float f;
    boolean ok;
    a = 2 + 3 * 4;
    f = a;
    ok = f >= 10.0;
    if (ok) { println(f); }
}
```

#### Paso 1 · Identificar nombres

En src/Lexer.cpp, Lexer::analyze recorre caracteres. En src/Token.h, LexerOutput reúne tokens y errores. El inicio de la salida muestra tres identificadores. Cuando se usa a de nuevo, se recupera la posición 0.

```
<MAIN> <(> <)> <{> <INT> <ID,0> <;> <FLOAT> <ID,1> <;>
<BOOLEAN> <ID,2> <;> <ID,0> <=> <NUM_INT> <+> <NUM_INT> <*> <NUM_INT> <;>
```

#### Paso 2 · Construir la tabla al recorrer las declaraciones

|Símbolo|Tipo|Ancho|Offset|Siguiente|
|---|---|---|---|---|
|a|int|4|0|4|
|f|float|8|4|12|
|ok|boolean|1|12|13|

#### Paso 3 · Subir por el árbol

3 * 4 tiene dos enteros. Al sumar 2, el resultado sigue siendo int. La asignación a f admite ampliar int a float. La comparación con 10.0 produce boolean. Por eso ok es apto para la condición del if.

El resultado de la consola fue PROGRAMA SEMÁNTICAMENTE VÁLIDO. Si te preguntan cuánto imprime, explica que 14 se deduce a mano. Esta fase solo comprueba que la instrucción sea válida y no ejecuta println.

### Por qué se multiplica primero

> Un parser de descenso recursivo divide el reconocimiento en métodos. El método que procesa la suma pide un término multiplicativo completo antes de construir el nodo de la suma.

#### Código · src/Parser.cpp, línea 1005

```
ASTNodePtr Parser::parseExpresionAditiva() {
    ASTNodePtr left = parseExpresionMultiplicativa();
    if (!left) {
        return nullptr;
    }
    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        Token op = advance();
        ASTNodePtr right = parseExpresionMultiplicativa();
        auto binary = makeNode(ASTKind::Binary, op, op.lexeme);
        addChild(binary, "left", left);
        addChild(binary, "right", right);
        left = binary;
    }
    return left;
}
```

#### Lectura del árbol · extracto de output/ast.txt

```
Binary +
  [left]
    Literal 2 (num_int)
  [right]
    Binary *
      [left]
        Literal 3 (num_int)
      [right]
        Literal 4 (num_int)
```

El operador de la raíz se aplica al final. Al leer 2 + 3 * 4, la llamada para el operando derecho consume 3 * 4. En 8 - 3 - 1, la instrucción left = binary conserva el primer resultado como hijo izquierdo. La agrupación queda (8 - 3) - 1.

#### Pregunta de práctica

¿Qué cambia al escribir (2 + 3) * 4? El nodo raíz pasa a ser la multiplicación. La suma queda a la izquierda. El tipo sigue siendo int aunque el valor matemático cambie.

### Cómo calcular arreglos y offsets

> Resuelve primero la dimensión más interna. En int[3][4], cada fila contiene cuatro enteros. Hay tres filas. La representación del tipo debe conservar ese orden.

#### Código · src/SemanticAnalyzer.cpp, línea 95

```
for (auto it = dimensions.rbegin(); it != dimensions.rend(); ++it) {
    int dim = *it;
    info.type = "array(" + std::to_string(dim) + ", " + info.type + ")";
    if (dim <= 0 || info.width > std::numeric_limits<std::int64_t>::max() / dim)
        return TypeInfo{"error", -1};
    info.width *= dim;
}
```

|Paso|Tipo construido|Cálculo|
|---|---|---|
|Base|int|4 bytes|
|Interior|array(4, int)|4 × 4 = 16|
|Exterior|array(3, array(4, int))|3 × 16 = 48|

#### Por qué se comprueba antes de multiplicar

Si el máximo representable es M y la dimensión positiva es d, solo se puede multiplicar si el ancho actual es menor o igual a M dividido entre d. La comprobación previa evita que un valor ya desbordado llegue a la tabla. Para sumar se verifica ancho <= M - offset.

Los campos width y offset usan enteros con signo de 64 bits. Cada dimensión se lee con from_chars y debe caber en int. Se rechazan dimensiones no positivas. El ancho de int del lenguaje LP se mantiene en 4 bytes.

#### Acceso por índice · analyzeIndex, línea 410

En matriz[i][j], el primer acceso quita la dimensión de tres filas. Su resultado es array(4, int). El segundo devuelve int. Ambos índices deben tener tipo int. Un valor de tipo float se rechaza aunque sea 1.0. S8 verifica tipos y base indexable. No garantiza que un índice entero esté dentro de los límites al ejecutar.

#### Ejercicio resuelto

Para char c, float v[3] e int n, los anchos son 1, 24 y 4. Los offsets son 0, 1 y 25. La siguiente posición es 29. El primer offset de otra función vuelve a cero.

### Funciones, parámetros y retorno

> Una firma resume el nombre, el tipo de retorno y los tipos de los parámetros en orden. Se registra antes de analizar los cuerpos para que las llamadas puedan consultar esa información.

#### Ejemplo · tests/semantico/invalidos/s9_llamada_funcion_invalida.lp

```
int sumar(int a, int b) {
    return a + b;
}
void main() {
    int r;
    r = func noExiste(1);
    r = func sumar(1);
    r = func sumar(1, 2.5);
}
```

#### Primera pasada · registerFunctionSignature

sumar queda en global como función con retorno int y parámetros [int, int]. La entrada de función tiene ancho cero. Los parámetros se insertan más tarde dentro del contexto sumar, con desplazamientos 0 y 4. El objeto r pertenece a main y recibe el offset 0.

#### Segunda pasada · analyzeCall, línea 583

|Llamada|Comprobación|Decisión|
|---|---|---|
|noExiste(1)|Búsqueda de firma|Falla porque falta la función.|
|sumar(1)|Cantidad|Se esperan dos argumentos.|
|sumar(1, 2.5)|Tipo en posición 2|No se permite float hacia int.|
|sumar(1, 2)|Firma completa|Devuelve int compatible con r.|

```
if (argTypes.size() != fn->paramTypes.size()) {
    // Se registra el error de cantidad.
}
// Dentro del recorrido de las posiciones compartidas
if (!isAssignable(fn->paramTypes[i], argTypes[i])) {
    // Se registra el error de tipo del argumento.
}
```

#### S10 · analyzeReturn, línea 695

En una función int, return 3.5 y return vacío fallan por razones distintas. Un void permite return vacío y rechaza devolver una expresión. Se comprueba cada return encontrado. Esto no demuestra que todas las rutas de una función retornen.

### Diagnosticar sin adivinar

> Empieza por la fase más temprana que falló. El mensaje NO EJECUTADO evita confundir una entrada rechazada antes de la semántica con un programa que ya pasó todas las reglas.

#### Un mismo objetivo con cuatro resultados

|Fragmento dentro de main|Fase decisiva|Razón|
|---|---|---|
|int a; @a = 2;|Léxica|El carácter @ impide formar el identificador.|
|int a a = 2;|Sintáctica|Falta el punto y coma de la declaración.|
|int a; a = "dos";|Semántica|La expresión es texto y el destino es int.|
|int a; a = 2;|Aceptado|Declaración y asignación compatibles.|

#### Ruta de diagnóstico · archivos en output/

|Archivo|Pregunta que responde|
|---|---|
|tokens.txt y errores.txt|¿Se reconocieron los lexemas?|
|resultado_sintactico.txt|¿La secuencia satisface la gramática?|
|errores_sintacticos.txt|¿Qué token se esperaba y en qué posición?|
|ast.txt y ast.json|¿Cómo se agruparon las expresiones?|
|tabla_simbolos.txt|¿Qué tipo y contexto recibió cada nombre?|
|errores_semanticos.txt|¿Qué uso incumplió una regla?|
|resultado_semantico.txt|¿Se ejecutó la fase y fue válida?|

#### Cómo se evitan errores en cascada

Si escribes a = x + 1 y solo declaras a, el identificador x genera el primer diagnóstico. El tipo interno error se propaga a la suma. isAssignable evita informar una segunda incompatibilidad derivada de ese dato ausente. La siguiente sentencia todavía puede producir un diagnóstico independiente.

#### Práctica de laboratorio

Ejecuta ej1_no_declarada.lp. El parser acepta el programa. La semántica señala x en la línea 3 e y en la línea 4. Declara ambas variables int al comienzo de main y repite. El propósito es explicar por qué el mismo patrón sintáctico cambia de estado al cambiar la tabla.

### Guion para la sustentación

> Prepara la demostración con el ejecutable compilado. Mantén visibles el archivo LP, la consola y la carpeta output. Abre las evidencias antes de pasar a otra prueba.

#### Primer minuto · explicar el alcance

«Nuestro compilador lee un archivo LP, reconoce los tokens y construye un árbol. Después consulta las declaraciones y comprueba tipos, condiciones y llamadas. La salida indica si el programa es válido y muestra dónde corregirlo».

Abre src/main.cpp y ubica execute_analysis_and_export. Explica qué condiciones habilitan cada fase. Si el laboratorio solo tiene Windows, utiliza los comandos de arranque rápido.

#### Segundo minuto · demostrar un caso válido

```
.\lexlp.exe tests/semantico/validos/02_arreglos_offsets.lp
Get-Content output/tabla_simbolos.txt -Encoding UTF8
Get-Content output/ast.txt -Encoding UTF8 -TotalCount 16
```

Señala las dimensiones 3 y 4 en el árbol. Calcula 48 en voz alta. Muestra que vector empieza en 48 y que el nombre matriz conserva el contexto main. Explica la diferencia entre memoria simbólica y memoria reservada.

#### Tercer minuto · demostrar el rechazo

```
.\lexlp.exe tests/semantico/invalidos/ej3_incompatibilidad_tipos.lp
Get-Content output/errores_semanticos.txt -Encoding UTF8
```

La sintaxis acepta ambas asignaciones. La semántica rechaza primero el float y luego el texto. Abre isAssignable y señala que la conversión implícita solo amplía int a float.

#### Cuarto minuto · responder con pruebas

```
.\lexlp.exe tests/semantico/invalidos/multiples_errores.lp
python tests/verificar.py
```

Explica que el primer comando devuelve un código distinto de cero porque detectó errores esperados. El verificador también compara estados, errores y tamaños. Los cuatro ejemplos antiguos de la raíz de tests se usan para comprobar el rechazo temprano.

#### Si te preguntan por Rust

src/main.rs conserva el prototipo léxico. La entrega integrada se compila con C++17 desde src/main.cpp. En la versión gráfica, ui/index.html carga app.js y style.css. La consola permite repetir el análisis sin dependencias de la ventana.

### Preguntas de examen

> Intenta responder cada pregunta antes de leer la explicación. Para comprobar tu respuesta, localiza el método o el caso de prueba indicado.

#### ¿Por qué hace falta una fase semántica?

La gramática acepta una asignación con un identificador a la izquierda y una expresión a la derecha. Solo al consultar la tabla puede determinarse que el identificador existe y que el tipo de la expresión es compatible.

#### ¿Qué diferencia hay entre lexema, token y nodo?

En edad = 20, edad es la cadena leída. El token la clasifica como identificador y guarda su posición. El nodo Identifier la sitúa como destino de una asignación en el árbol. La entrada de la tabla aporta su tipo.

#### ¿Qué significa que un atributo sea sintetizado?

Un dato como el ancho de un arreglo se obtiene a partir del ancho de su elemento y de la dimensión. El contexto, en cambio, se establece al entrar en una función y se utiliza al visitar sus declaraciones.

#### ¿Pueden dos funciones declarar la misma variable?

Sí. lookupInContext distingue pares de nombre y contexto. Un parámetro y una variable local del mismo nombre dentro de la misma función sí chocan. El diseño maneja ámbitos por función y main, sin un ámbito nuevo por cada llave.

#### ¿Por qué if (a) falla cuando a es int?

S7 exige boolean. Una comparación como a > 0 produce boolean según S6. El cambio corrige la condición sin alterar el tipo de a. Para probarlo, abre s7_condicion_no_booleana.lp.

#### ¿Una asignación válida garantiza un valor correcto?

No. Validar tipos no evalúa la fórmula ni comprueba todos los errores posibles de ejecución. Por ejemplo, revisar que una posición sea int no prueba que exista dentro del arreglo.

#### ¿Qué prueba añadirías si cambia la gramática?

Añadiría un caso mínimo aceptado, otro rechazado en la fase esperada y uno integrado. Verificaría que el AST conserva los roles que usa el semántico. Si cambia una dimensión, comprobaría también el offset del símbolo siguiente.

#### Repaso final sin apuntes

Explica el trayecto de una variable en cinco pasos. Reconocer el lexema, construir el nodo, insertar su declaración, consultar su tipo y validar su uso. Si puedes ubicar cada paso en su archivo, ya tienes una demostración basada en el código.
