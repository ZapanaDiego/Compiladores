# Informe Técnico Final — LexLP Studio (Lenguaje LP)

**Proyecto:** LexLP Studio — Analizador Léxico, Sintáctico (AST) y Semántico para el lenguaje LP  
**Curso:** Compiladores  
**Fecha:** 14 de diciembre de 2026  
**Lenguaje / Stack:** C++17 (`g++ -Wall -Wextra`), GTK 3, WebKit2GTK 4.1, HTML5 / CSS3 / JavaScript

---

## 1. Resumen y Arquitectura General

**LexLP Studio** implementa las tres fases del *front-end* de un compilador para el lenguaje **LP** en un único motor modular en C++17, accesible tanto por **línea de comandos (CLI)** como mediante una **interfaz gráfica de escritorio (GUI)** sobre GTK 3 + WebKit2GTK.

```text
Código fuente (.lp / editor GUI)
        │
        ▼
[Fase 1] Lexer::analyze() ────────► tokens + SymbolTable léxica (<ID, pos>) + errores léxicos
        │ (si 0 errores léxicos)
        ▼
[Fase 2] Parser::parse() ─────────► AST tipado con roles + errores sintácticos
        │ (si aceptado sintácticamente)
        ▼
[Fase 3] SemanticAnalyzer::analyze() ─► SemanticSymbolTable (6 campos) + errores semánticos (S1–S10)
        │
        ├── output/tokens.txt, output/errores.txt
        ├── output/errores_sintacticos.txt, output/resultado_sintactico.txt, output/ast.txt, output/ast.json
        └── output/tabla_simbolos.txt (6 campos), output/errores_semanticos.txt, output/resultado_semantico.txt
        │
        ▼
JSON IPC (showResults) ──► GUI (6 pestañas: Tokens, Tabla de Símbolos, Errores, Sintáctico, AST, Semántico)
```

Si la fase léxica o sintáctica presenta errores, las fases posteriores no se ejecutan para evitar cascadas de falsos positivos, registrando `NO EJECUTADO` / `ANÁLISIS SEMÁNTICO NO EJECUTADO` en los reportes correspondientes.

---

## 2. Fase 1: Analizador Léxico (`src/Lexer.*`, `src/Token.h`)

El escáner léxico opera en una sola pasada con *lookahead* y regla del prefijo más largo (*Maximal Munch*), manteniendo línea y columna (base 1):

- **Categorías de tokens:** palabras reservadas (`int`, `float`, `char`, `boolean`, `void`, `if`, `else`, `while`, `for`, `scanf`, `println`, `main`, `return`, `func`), identificadores (`ID`, emitidos como `<ID, pos>`), literales numéricos (`NUM_INT`, `NUM_DEC`), literales de texto (`TEXTO`, normalizando comillas tipográficas UTF-8 `“ ”`), literales booleanos (`BOOL_LIT`: `true`, `false`), literales de carácter (`CHAR_LIT`: `'a'` y secuencias de escape `\n`, `\t`, `\'`, `\\`), operadores (`=`, `+`, `-`, `*`, `/`, `%`, `&&`, `||`, `!`, `COMP`) y delimitadores (`( ) [ ] { } , ;`).
- **Descarte y limpieza:** omite BOM UTF-8 inicial, espacios en blanco y comentarios de línea (`//...\n`).
- **Consolidación de errores:** absorbe lexemas mal formados completos (`1.2.3`, `42.`, `123abc`, `@var`, `$precio`, cadenas o caracteres sin cerrar) como un único `ERROR_LEXICO` sin contaminar la tabla léxica de identificadores.

---

## 3. Fase 2: Analizador Sintáctico y AST (`src/Parser.*`, `src/AST.*`)

El parser se implementa mediante **descenso recursivo predictivo** consumiendo directamente el vector de `Token` producido por el lexer:

- **Cobertura gramatical:** `PROGRAMA`, `LISTA_FUNCIONES`, `DECLARACION_FUNCION`, `PARAMETROS`, `PRINCIPAL`, `BLOQUE`, `LISTA_VARIABLES`, `LISTA_ID`, `ASIGNACION`, `COMPLEMENTO`, `FUNCION`, `LECTURA` (`scanf`), `ESCRITURA` (`println`), `SELECCION` (`if`/`else`), `MIENTRAS` (`while`), `RETORNO` (`return [EXPRESION];`) y la jerarquía completa de expresiones (`||`, `&&`, relacionales `COMP`, aditivas, multiplicativas, unarias y factores).
- **Compatibilidad:** acepta `void main()` y `main()`, dimensiones prefijas (`int[3][4] m;`) y postfijas (`int m[3][4];`, incluyendo `int a[5], b[10];`), asignación a arreglos (`v[i] = ...;`), `;` opcional tras `func` como comando y `return;` vacío para funciones `void`.
- **AST (`src/AST.*`):** cada `ASTNode` almacena `kind`, `value`, `valueType`, `token` (ubicación exacta) e hijos etiquetados por rol (`condition`, `then`, `else`, `body`, `left`, `right`, `declarator`, `argument`, etc.). Los operadores binarios se construyen con asociatividad por la izquierda. El árbol se exporta a `output/ast.txt` y `output/ast.json` y se visualiza de forma navegable en la pestaña **AST** de la GUI.
- **Recuperación:** mediante `recoverCommand()`, `recoverTopLevel()` y `synchronize()` consciente de llaves, reporta múltiples errores sintácticos con línea, columna, token encontrado y esperado.

---

## 4. Fase 3: Analizador Semántico y Tabla de Símbolos

El núcleo semántico se implementa en `src/SemanticAnalyzer.h/.cpp` y `src/SymbolTable.h/.cpp`.

### 4.1 Atributos Semánticos

Durante el recorrido dirigido por la sintaxis sobre el AST se propagan y sintetizan cinco atributos principales:

| Atributo | Clase / Uso | Descripción |
| :--- | :--- | :--- |
| `type` | `TypeInfo` / `SymbolEntry.type` | Tipo inferido o declarado (`int`, `float`, `char`, `boolean`, `void`, `texto`, `array(N, T)` o `error`). |
| `width` | `TypeInfo.width` / `SymbolEntry.width` | Ancho en bytes calculado según reglas fijas (sin `sizeof`). |
| `context` | `currentContext` / `SymbolEntry.context` | Ámbito actual: `"global"` (funciones), nombre de función (`id`) o `"main"`. |
| `offset` | `currentOffset` / `SymbolEntry.offset` | Desplazamiento acumulado en bytes dentro del ámbito actual. |
| `lexval` | `ASTNode.value` / `SymbolEntry.name` | Lexema del identificador, literal u operador en el AST. |

### 4.2 Estructura de la Tabla de Símbolos Semántica (`SemanticSymbolTable`)

Se preserva la `SymbolTable` léxica original para `<ID, pos>` y se incorpora `SemanticSymbolTable` con registros `SymbolEntry` de **6 campos**:

```cpp
struct SymbolEntry {
    std::string name;      // Nombre (lexval)
    std::string type;      // Tipo (básico o array(N, T))
    int width = 0;         // Ancho en bytes
    int offset = 0;        // Desplazamiento en el contexto
    std::string context;   // "global", <id_funcion> o "main"
    std::string category;  // "funcion", "parametro" o "variable"
    int line = 0;          // Línea de declaración (para diagnósticos S2)
    std::vector<std::string> paramTypes; // Firma de parámetros (para S9)
};
```

Las operaciones principales son `addTS(entry)` (inserción en $O(1)$ verificando unicidad por par `(context, name)`), `existsInContext`, `lookup(name, context)` (búsqueda local seguida de global), `lookupFunction(name)`, `exportSemanticToFile()` (6 columnas separadas por tabulador) y `to_semantic_json()` (consumido por la GUI).

### 4.3 Reglas de Especificación (3.1 – 3.6)

- **3.1 / 3.2 (Contextos y desplazamiento):** El análisis de `Program` realiza dos pasadas. En la primera registra las declaraciones de funciones en `"global"` (`width = 0`, `offset = 0`, `category = "funcion"`), permitiendo llamadas sin depender del orden de declaración. En la segunda analiza cada función fijando `context = id` y `offset = 0`, y luego `main` con `context = "main"` y `offset = 0`.
- **3.3 (Tamaños fijos):** `char = 1`, `boolean = 1`, `int = 4`, `float = 8`, `void = 0`.
- **3.4 (Arreglos):** Las dimensiones se resuelven de derecha a izquierda: `int[3][4] matriz` produce `type = array(3, array(4, int))` y `width = 3 * (4 * 4) = 48` bytes. Se valida que cada dimensión sea estrictamente positiva (`> 0`).
- **3.5 / 3.6 (Declaración y `offset += width`):** Cada parámetro (`category = "parametro"`) y variable local (`category = "variable"`) se inserta con el `offset` vigente y actualiza `offset = offset + width`.

### 4.4 Reglas de Validación Semántica (S1 – S10)

- **S1 (Uso de identificadores declarados):** Todo `Identifier` en expresiones, asignaciones, `scanf`, `println` e índices debe existir en el contexto visible; también se rechaza usar una función como variable.
- **S2 (Unicidad en el mismo ámbito):** Se rechazan funciones duplicadas en `"global"`, parámetros duplicados, variables redeclaradas y colisiones entre parámetro y variable en el mismo contexto.
- **S3 (Asignaciones):** Se permite igualdad exacta de tipos y promoción implícita `int -> float`. Se rechazan explícitamente `float -> int` (pérdida de precisión), `texto -> int` y asignaciones de resultado `void`.
- **S4 (Aritméticas):** `+`, `-`, `*`, `/` requieren operandos numéricos (`int`/`float`) con promoción `int + float -> float`; `%` exige ambos `int`; unario `+`/`-` exige numérico.
- **S5 (Lógicas):** `&&`, `||` y `!` exigen operandos `boolean` y retornan `boolean`.
- **S6 (Relacionales):** `<`, `<=`, `>`, `>=`, `==`, `!=` verifican `isComparable` (`int` con `float` permitido; `texto` con `int` o `boolean < boolean` rechazados) y retornan `boolean`.
- **S7 (Condiciones):** `if` y `while` exigen una condición de tipo `boolean`, continuando el análisis de los bloques internos tras reportar el error.
- **S8 (Arreglos):** Toda indexación `a[i]` exige índice `int` y base `array(N, T)`, devolviendo el tipo elemento `T` para soportar arreglos multidimensionales (`m[i][j]`) y detectar sobre-indexación o indexación de escalares.
- **S9 (Llamadas `func`):** Verifica existencia de la función, número exacto de argumentos y compatibilidad de cada argumento con su parámetro (`int -> float` permitido).
- **S10 (Retorno `return`):** En funciones `void` (incluyendo `main`) se rechaza `return expr;` y se acepta `return;`; en funciones con tipo se rechaza `return;` vacío y se exige compatibilidad con el tipo de retorno.

Cuando ocurre un error en una subexpresión, se propaga el tipo centinela `error` para evitar cascadas redundantes y continuar reportando el resto de errores del programa en una sola pasada.

---

## 5. Interfaz Gráfica y Pruebas Automatizadas

- **GUI (`ui/`):** La pestaña **Tabla de Símbolos** renderiza las 6 columnas (`Nombre`, `Tipo`, `Ancho`, `Offset`, `Contexto`, `Categoría`) con etiquetas de categoría y respaldo léxico si la fase semántica no se ejecuta. La nueva pestaña **Semántico** muestra el banner de estado (`PROGRAMA SEMÁNTICAMENTE VÁLIDO`, `INVÁLIDO` o `NO EJECUTADO`), contador y tabla detallada de errores (`Línea`, `Columna`, `Tipo`, `Símbolo`, `Descripción`), utilizando `textContent`/`createElement` para prevenir inyección HTML. El selector incluye muestras semánticas válidas e inválidas.
- **Suites automatizadas (`Makefile`):**
  - `make clean && make`: compila con `-Wall -Wextra` sin advertencias.
  - `make test`: ejecuta los 12 casos válidos y 15 casos inválidos de `tests/sintactico/` y `tests/e2/`.
  - `make test-ast`: verifica generación de `output/ast.txt` y validez JSON de `output/ast.json`.
  - `make test-semantic`: ejecuta los **6 casos válidos** y **14 casos inválidos** de `tests/semantico/`, comprobando código de salida, `output/resultado_semantico.txt`, cabecera de 6 columnas en `output/tabla_simbolos.txt` y contenido de `output/errores_semanticos.txt`.

---

## 6. Evidencias Reales de Ejecución (`./lexlp`)

Las siguientes salidas fueron obtenidas ejecutando directamente el binario compilado `./lexlp` sobre las pruebas del repositorio.

### 6.1 Caso válido: Arreglos 1D/2D y cálculo de anchos y offsets (`tests/semantico/validos/02_arreglos_offsets.lp`)

```text
$ ./lexlp tests/semantico/validos/02_arreglos_offsets.lp
Resultado sintáctico: ACEPTADO
AST guardado en output/ast.txt y output/ast.json
Resultado semántico: PROGRAMA SEMÁNTICAMENTE VÁLIDO
Resultados guardados en la carpeta output/
```

Contenido real de `output/tabla_simbolos.txt`:

```text
Nombre	Tipo	Ancho	Offset	Contexto	Categoría
matriz	array(3, array(4, int))	48	0	main	variable
vector	array(5, float)	40	48	main	variable
letras	array(2, char)	2	88	main	variable
i	int	4	90	main	variable
j	int	4	94	main	variable
```

Se observa la verificación exacta: `3 * 4 * 4 = 48`, `5 * 8 = 40` (offset `48`), `2 * 1 = 2` (offset `88`), `int = 4` (offsets `90` y `94`).

### 6.2 Caso válido integral: Contextos independientes y reinicio de offsets (`tests/semantico/validos/06_integral_semantico.lp`)

Contenido real de `output/tabla_simbolos.txt`:

```text
Nombre	Tipo	Ancho	Offset	Contexto	Categoría
calcularPromedio	float	0	0	global	funcion
imprimirEstado	void	0	0	global	funcion
sumaTotal	int	4	0	calcularPromedio	parametro
cantidad	int	4	4	calcularPromedio	parametro
p	float	8	8	calcularPromedio	variable
aprobado	boolean	1	0	imprimirEstado	parametro
grado	char	1	1	imprimirEstado	parametro
notas	array(3, int)	12	0	main	variable
i	int	4	12	main	variable
acum	int	4	16	main	variable
promedio	float	8	20	main	variable
ok	boolean	1	28	main	variable
categoria	char	1	29	main	variable
```

Cada función (`calcularPromedio`, `imprimirEstado`) y `main` reinician `offset = 0` de manera independiente.

### 6.3 Casos inválidos (Ejemplos 1–4 del enunciado: S1, S2, S3, S4 y S7)

```text
$ ./lexlp tests/semantico/invalidos/ej1_no_declarada.lp
Línea 3 [Variable no declarada] (x): El identificador 'x' no ha sido declarado en el contexto 'main'.
Línea 4 [Variable no declarada] (y): El identificador 'y' no ha sido declarado en el contexto 'main'.
Resultado semántico: PROGRAMA SEMÁNTICAMENTE INVÁLIDO

$ ./lexlp tests/semantico/invalidos/ej2_redeclaracion.lp
Línea 4 [Redeclaración] (a): La variable 'a' ya fue declarada en el contexto 'main' (línea 3).
Resultado semántico: PROGRAMA SEMÁNTICAMENTE INVÁLIDO

$ ./lexlp tests/semantico/invalidos/ej3_incompatibilidad_tipos.lp
Línea 6 [Incompatibilidad de tipos] (a): No se puede asignar un valor de tipo 'float' a 'a' de tipo 'int'.
Línea 7 [Incompatibilidad de tipos] (a): No se puede asignar un valor de tipo 'texto' a 'a' de tipo 'int'.
Resultado semántico: PROGRAMA SEMÁNTICAMENTE INVÁLIDO

$ ./lexlp tests/semantico/invalidos/ej4_expresion_condicion_invalida.lp
Línea 4 [Operación aritmética inválida] (+): El operador aritmético '+' requiere operandos numéricos ('int' o 'float'), se encontró 'texto' y 'int'.
Línea 5 [Condición inválida] (if): La condición de 'if' debe ser de tipo 'boolean', se encontró 'int'.
Resultado semántico: PROGRAMA SEMÁNTICAMENTE INVÁLIDO
```

### 6.4 Recuperación de múltiples errores en una sola pasada (`tests/semantico/invalidos/multiples_errores.lp`)

Contenido real de `output/errores_semanticos.txt`:

```text
Línea	Tipo	Símbolo	Descripción
3	Tipo de retorno inválido	return	La función 'duplicada' debe retornar tipo 'int', pero se encontró 'float'.
8	Redeclaración	a	La variable 'a' ya fue declarada en el contexto 'main' (línea 7).
12	Incompatibilidad de tipos	a	No se puede asignar un valor de tipo 'float' a 'a' de tipo 'int'.
13	Variable no declarada	noDeclarada	El identificador 'noDeclarada' no ha sido declarado en el contexto 'main'.
14	Condición inválida	if	La condición de 'if' debe ser de tipo 'boolean', se encontró 'int'.
15	Índice de arreglo inválido	[]	El índice de acceso a arreglo debe ser de tipo 'int', se encontró 'float'.
15	Operación aritmética inválida	+	El operador aritmético '+' requiere operandos numéricos ('int' o 'float'), se encontró 'texto' y 'int'.
17	Llamada a función inválida	duplicada	La función 'duplicada' espera 1 argumento(s), pero se proporcionaron 2.
18	Tipo de retorno inválido	return	Una función 'void' (contexto 'main') no puede retornar una expresión.
```

---

## 7. Conclusiones

El compilador **LexLP Studio** integra de manera consistente las fases léxica, sintáctica (con generación de AST) y semántica (con tabla de símbolos de 6 campos, cálculo determinista de anchos/offsets y verificación exhaustiva de S1–S10). Todas las suites (`make test`, `make test-ast` y `make test-semantic`) pasan con cero advertencias de compilación (`-Wall -Wextra`), dejando una base sólida para futuras fases de generación de código intermedio.
