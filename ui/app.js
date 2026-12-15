// Bridge de comunicación con C++
window.analyzeCode = function(code) {
  return new Promise((resolve) => {
    window.showResults = function(jsonStr) {
      resolve(jsonStr);
    };
    window.webkit.messageHandlers.ipc.postMessage(code);
  });
};

// Manejo de pestañas
document.querySelectorAll('.tab-btn').forEach(btn => {
  btn.addEventListener('click', () => {
    document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('active'));
    document.querySelectorAll('.tab-pane').forEach(p => p.classList.remove('active'));
    
    btn.classList.add('active');
    document.getElementById(btn.dataset.tab).classList.add('active');
  });
});

// Contador de línea y columna en el editor
const editor = document.getElementById('codeEditor');
const lineNumbers = document.getElementById('lineNumbers');
const lineColCounter = document.getElementById('lineColCounter');

editor.addEventListener('input', handleEditorInput);
editor.addEventListener('keyup', updateCursorPos);
editor.addEventListener('click', updateCursorPos);
editor.addEventListener('scroll', syncLineNumbersScroll);

function updateLineNumbers() {
  const totalLines = editor.value.split('\n').length;
  let numbers = '';
  for (let i = 1; i <= totalLines; i++) {
    numbers += String(i);
    if (i < totalLines) numbers += '\n';
  }
  lineNumbers.textContent = numbers;
  syncLineNumbersScroll();
}

function syncLineNumbersScroll() {
  lineNumbers.scrollTop = editor.scrollTop;
}

function updateCursorPos() {
  const text = editor.value.substring(0, editor.selectionStart);
  const lines = text.split('\n');
  const line = lines.length;
  const col = lines[lines.length - 1].length + 1;
  lineColCounter.textContent = `L: ${line} | C: ${col}`;
}

function handleEditorInput() {
  updateLineNumbers();
  updateCursorPos();
}

updateLineNumbers();
updateCursorPos();

// Colección de pruebas disponibles correspondientes a tests/
const testSamples = {
  syntax_valid: `
// ==========================================
// Sintaxis válida para el Entregable 1
// ==========================================
void main() {
    int edad;
    float promedio;
    edad = 20;
    promedio = 15.5;
}`,
  syntax_invalid: `
// ==========================================
// Sintaxis inválida: falta un punto y coma
// ==========================================
void main() {
    int edad
    edad = 20;
}`,
  basic: `
// ==========================================
// Prueba Básica: Expresiones Aritméticas y Variables
// ==========================================
void main() {
    int valorA = 10;
    int valorB = 25;
    float total = valorA + valorB * 2.5;
    println("Calculo finalizado exitosamente");
    return;
}`,
  complete: `
// ==========================================
// Prueba Completa: Cobertura Integral de Reglas Léxicas
// ==========================================
void main() {
    int datos[10];
    float promedio = 17.75;
    boolean habilitado = 1;
    char letra = 65;

    // Estructuras de control y operadores relacionales/lógicos
    int indice = 0;
    while (indice < 10) {
        datos[indice] = indice * 2;
        indice = indice + 1;
    }

    for (int k = 0; k <= 5; k = k + 1) {
        if (k % 2 == 0 && !habilitado || promedio >= 15.0) {
            println("Condicion satisfecha");
        } else {
            scanf(datos[k]);
        }
    }

    if (indice != 0) {
        return;
    }
}`,
  errors: `
// ==========================================
// Prueba de Errores Léxicos
// ==========================================
void main() {
    int @variableInvalida = 100;
    float $precio = 45.99;
    int errorAnd = a & b;
    int errorOr = c | d;
    float numeroInvalido = 1.2.3;
    println("Cadena sin cerrar correctamente);
    return;
}`,
  edge_cases: `
// ==========================================
// Prueba de Casos Límite (Edge Cases)
// ==========================================
void main() {
    // 1. Identificadores válidos con guiones bajos iniciales y números
    int _contador = 1;
    int __init__ = 0;
    int _var123 = 50;

    // 2. Errores numéricos: múltiples puntos y puntos sin decimales
    float errPunto1 = 42.;
    float errPuntosMultiples = 1..2;
    float errTriple = 1.2.3.4;

    // 3. Números pegados a letras (Inválidos)
    int errNumId = 123abc;
    float errDecId = 1.2x;

    // 4. Cadenas válidas con comillas escapadas
    println("Mensaje con \\"comillas\\" internas");

    // 5. Operadores contiguos y comparaciones
    int a = 10;
    int b = 20;
    if (a <= b && !(_contador != 0)) {
        a = a + + b;
    }

    // 6. Comentario de cierre
    return;
}`,
  standard: `void main() {
    int edad = 20;
    float promedio = 15.5;
    if (edad >= 18) {
        println("Mayor de edad");
    }
    int @errorLexico = 99;
    return;
}`,
  e2_integral: `
// ==========================================
// Entregable 2: ejemplo integral
// ==========================================
void main() {
    int edad;
    float promedio;
    edad = 20;
    promedio = 15.5;
    if (edad >= 18 && edad <= 60) {
        println("Edad valida");
    } else {
        println("Edad no valida");
    }
    while (edad > 0) {
        edad = edad - 1;
    }
    return;
}`,
  e2_funciones: `
// ==========================================
// Entregable 2: funciones, parámetros y llamadas
// ==========================================
int suma(int a, int b) {
    int r;
    r = a + b;
    return r;
}

void main() {
    int x;
    x = func suma(2, 3);
    println(x);
    return;
}`,
  e2_io: `
// ==========================================
// Entregable 2: entrada/salida y arreglos
// ==========================================
void main() {
    int datos[10];
    int i;
    i = 0;
    scanf(datos[0], i);
    println("Valor", datos[0], 42);
    datos[1] = i + 1;
    return;
}`,
  sem_valid: `
// ==========================================
// Semántico válido: tipos, arreglos, funciones y promoción int->float
// ==========================================
float promedio2(int a, int b) {
    float res;
    res = (a + b) / 2.0;
    return res;
}

void main() {
    int[3][4] matriz;
    int i;
    float prom;
    char letra;
    boolean activo;

    i = 0;
    letra = 'A';
    activo = true;
    matriz[0][1] = 10;
    prom = func promedio2(matriz[0][1], 20);

    if (activo && prom >= 10.0) {
        println("Promedio:", prom, letra);
    } else {
        println("Bajo");
    }
    return;
}`,
  sem_invalid_s1_s3: `
// ==========================================
// Semántico inválido: S1 (no declarada), S2 (redeclaración), S3 (tipos)
// ==========================================
void main() {
    int a;
    int a;
    float b;
    b = 3.5;
    a = b;
    a = "hola";
    x = 10;
}`,
  sem_invalid_expr_ctrl: `
// ==========================================
// Semántico inválido: S4, S5, S6, S7, S8, S9 y S10
// ==========================================
int doble(int n) {
    return 3.5;
}

void main() {
    int a;
    int v[5];
    float f;
    boolean ok;

    a = 1;
    f = 2.5;
    ok = true;
    a = "texto" + 5;
    ok = a && ok;
    if (a + 1) {
        v[f] = 10;
    }
    a = func doble(1, 2);
    return a;
}`
};

// Cargar prueba seleccionada desde el desplegable
function loadSelectedSample() {
  const select = document.getElementById('sampleSelect');
  const selectedKey = select.value;
  if (testSamples[selectedKey]) {
    editor.value = testSamples[selectedKey];
    editor.scrollTop = 0;
    editor.scrollLeft = 0;
    editor.selectionStart = 0;
    editor.selectionEnd = 0;
    handleEditorInput();
  }
}

// Ejecución del análisis y renderizado modular
async function executeAnalysis() {
  const code = editor.value;
  if (!code.trim()) return;

  try {
    // Invocación al backend C++ vía WebView
    const rawResponse = await window.analyzeCode(code);
    const data = JSON.parse(rawResponse);

    renderTokens(data.tokens || []);
    renderSymbolTable(data.semanticSymbols, data.symbols || [], data.semantic || {});
    renderErrors(data.errors || []);
    renderSyntax(data.syntax || {});
    renderAST(data.ast || null);
    renderSemantic(data.semantic || {});
  } catch (err) {
    console.error("Error al procesar la comunicación con C++:", err);
    const status = document.getElementById('syntaxResult');
    if (status) {
      status.className = 'syntax-result syntax-rejected';
      status.textContent = 'No se pudo obtener el resultado del analizador.';
    }
    const semStatus = document.getElementById('semanticResult');
    if (semStatus) {
      semStatus.className = 'syntax-result syntax-rejected';
      semStatus.textContent = 'No se pudo obtener el resultado semántico.';
    }
  }
}

// Módulo 1: Renderizado de Tokenss
function renderTokens(tokens) {
  const container = document.getElementById('tokensContainer');
  document.getElementById('tokenCount').textContent = tokens.length;
  container.innerHTML = '';

  if (tokens.length === 0) {
    container.innerHTML = '<div class="empty-state">No se reconocieron tokens.</div>';
    return;
  }

  tokens.forEach(t => {
    const tag = document.createElement('div');
    const isID = t.type === 'ID';
    const isNum = t.type === 'NUM_INT' || t.type === 'NUM_DEC' || t.type === 'BOOL_LIT';
    const isKw = ['INT','FLOAT','CHAR','BOOLEAN','VOID','IF','ELSE','FOR','WHILE','SCANF','PRINTLN','MAIN','RETURN','FUNC'].includes(t.type);
    const isOp = ['=', '+', '-', '*', '/', '%', '&&', '||', '!', 'COMP'].includes(t.type);
    const isSym = ['(', ')', '[', ']', '{', '}', ',', ';'].includes(t.type);
    const isStr = t.type === 'TEXTO' || t.type === 'CHAR_LIT';
    
    let extraClass = '';
    if (isID) extraClass = 'id-token';
    else if (isNum) extraClass = 'num-token';
    else if (isKw) extraClass = 'kw-token';
    else if (isOp) extraClass = 'op-token';
    else if (isSym) extraClass = 'sym-token';
    else if (isStr) extraClass = 'str-token';

    tag.className = `token-tag ${extraClass}`;
    tag.title = `Lexema: ${t.lexeme} | Línea: ${t.line}, Columna: ${t.col}`;

    // Formato de salida exigido: <ID, pos> o <TIPO>
    tag.textContent = t.attr !== null && t.attr !== undefined 
      ? `<${t.type}, ${t.attr}>` 
      : `<${t.type}>`;
      
    container.appendChild(tag);
  });
}

// Módulo 2: Renderizado de Tabla de Símbolos (6 campos semánticos)
function renderSymbolTable(semanticSymbols, lexicalSymbols, semantic) {
  const tbody = document.getElementById('symbolTableBody');
  const counter = document.getElementById('symbolCount');
  tbody.innerHTML = '';

  const hasSemantic = Array.isArray(semanticSymbols) && semanticSymbols.length > 0;
  if (hasSemantic) {
    counter.textContent = semanticSymbols.length;
    semanticSymbols.forEach(s => {
      const tr = document.createElement('tr');

      const tdName = document.createElement('td');
      const codeName = document.createElement('code');
      codeName.textContent = s.name;
      tdName.appendChild(codeName);

      const tdType = document.createElement('td');
      const codeType = document.createElement('code');
      codeType.className = 'sym-type-code';
      codeType.textContent = s.type;
      tdType.appendChild(codeType);

      const tdWidth = document.createElement('td');
      tdWidth.textContent = s.width;

      const tdOffset = document.createElement('td');
      tdOffset.textContent = s.offset;

      const tdContext = document.createElement('td');
      tdContext.textContent = s.context;

      const tdCategory = document.createElement('td');
      const badge = document.createElement('span');
      const cat = String(s.category || '').toLowerCase();
      badge.className = `sym-cat-badge cat-${cat}`;
      badge.textContent = s.category;
      tdCategory.appendChild(badge);

      tr.appendChild(tdName);
      tr.appendChild(tdType);
      tr.appendChild(tdWidth);
      tr.appendChild(tdOffset);
      tr.appendChild(tdContext);
      tr.appendChild(tdCategory);
      tbody.appendChild(tr);
    });
    return;
  }

  if (semantic && semantic.executed) {
    counter.textContent = 0;
    tbody.innerHTML = '<tr><td colspan="6" class="empty-cell">No hay símbolos registrados en la tabla semántica.</td></tr>';
    return;
  }

  if (Array.isArray(lexicalSymbols) && lexicalSymbols.length > 0) {
    counter.textContent = lexicalSymbols.length;
    lexicalSymbols.forEach(s => {
      const tr = document.createElement('tr');

      const tdName = document.createElement('td');
      const codeName = document.createElement('code');
      codeName.textContent = s.id;
      tdName.appendChild(codeName);

      ['—', '—', '—', '—'].forEach(dash => {
        const td = document.createElement('td');
        td.textContent = dash;
        tr.appendChild(td);
      });

      const tdCategory = document.createElement('td');
      const badge = document.createElement('span');
      badge.className = 'sym-cat-badge cat-lexico';
      badge.textContent = `léxico #${s.pos}`;
      tdCategory.appendChild(badge);

      tr.insertBefore(tdName, tr.firstChild);
      tr.appendChild(tdCategory);
      tbody.appendChild(tr);
    });
    return;
  }

  counter.textContent = 0;
  tbody.innerHTML = '<tr><td colspan="6" class="empty-cell">No hay símbolos registrados.</td></tr>';
}

// Módulo 3: Renderizado de Errores Léxicos
function renderErrors(errors) {
  const tbody = document.getElementById('errorsTableBody');
  document.getElementById('errorCount').textContent = errors.length;
  tbody.innerHTML = '';

  if (errors.length === 0) {
    tbody.innerHTML = '<tr><td colspan="4" class="empty-cell">✓ Sin errores léxicos.</td></tr>';
    return;
  }

  errors.forEach(e => {
    const tr = document.createElement('tr');

    const tdLine = document.createElement('td');
    tdLine.textContent = e.line;
    const tdCol = document.createElement('td');
    tdCol.textContent = e.col;
    const tdLexeme = document.createElement('td');
    const code = document.createElement('code');
    code.textContent = e.lexeme;
    tdLexeme.appendChild(code);
    const tdResult = document.createElement('td');
    const strong = document.createElement('strong');
    strong.textContent = 'ERROR_LEXICO';
    tdResult.appendChild(strong);

    tr.appendChild(tdLine);
    tr.appendChild(tdCol);
    tr.appendChild(tdLexeme);
    tr.appendChild(tdResult);
    tbody.appendChild(tr);
  });
}

// Módulo 4: Renderizado del Resultado Sintáctico
function renderSyntax(syntax) {
  const status = document.getElementById('syntaxResult');
  const tbody = document.getElementById('syntaxTableBody');
  const counter = document.getElementById('syntaxCount');
  if (!status || !tbody || !counter) return;

  status.className = 'syntax-result';
  tbody.innerHTML = '';

  if (!syntax || syntax.executed === false) {
    status.classList.add('syntax-skipped');
    status.textContent = 'Análisis sintáctico no ejecutado: corrige primero los errores léxicos.';
    counter.textContent = '—';
    tbody.innerHTML = '<tr><td colspan="5" class="empty-cell">Sin análisis sintáctico.</td></tr>';
    return;
  }

  const errors = syntax.errors || [];
  counter.textContent = errors.length;

  if (syntax.accepted) {
    status.classList.add('syntax-accepted');
    status.textContent = '✓ Programa aceptado sintácticamente.';
    tbody.innerHTML = '<tr><td colspan="5" class="empty-cell">Sin errores sintácticos.</td></tr>';
    return;
  }

  status.classList.add('syntax-rejected');
  status.textContent = '✗ Programa rechazado: se encontraron errores sintácticos.';
  if (errors.length === 0) {
    tbody.innerHTML = '<tr><td colspan="5" class="empty-cell">El parser no reportó detalles.</td></tr>';
    return;
  }

  errors.forEach(e => {
    const tr = document.createElement('tr');
    [e.line, e.col, e.found, e.expected, e.message].forEach(value => {
      const td = document.createElement('td');
      td.textContent = value;
      tr.appendChild(td);
    });
    tbody.appendChild(tr);
  });
}

// Módulo 5: Renderizado del Árbol de Sintaxis Abstracta
function renderAST(ast) {
  const container = document.getElementById('astContainer');
  const counter = document.getElementById('astCount');
  if (!container || !counter) return;

  container.innerHTML = '';

  if (!ast) {
    counter.textContent = '—';
    container.innerHTML = '<div class="empty-state">AST no disponible: corrige primero los errores léxicos o sintácticos.</div>';
    return;
  }

  let total = 0;

  function buildNode(node) {
    total += 1;

    const li = document.createElement('li');
    const details = document.createElement('details');
    details.open = true;

    const summary = document.createElement('summary');
    const kind = document.createElement('span');
    kind.className = 'ast-kind';
    kind.textContent = node.type || 'Nodo';
    summary.appendChild(kind);

    if (node.value !== undefined && node.value !== null && node.value !== '') {
      const value = document.createElement('span');
      value.className = 'ast-value';
      value.textContent = ` ${node.value}`;
      summary.appendChild(value);
    }

    if (node.valueType) {
      const valueType = document.createElement('span');
      valueType.className = 'ast-type';
      valueType.textContent = ` (${node.valueType})`;
      summary.appendChild(valueType);
    }

    details.appendChild(summary);

    if (Array.isArray(node.children) && node.children.length > 0) {
      const ul = document.createElement('ul');
      node.children.forEach(child => {
        if (!child || !child.node) return;
        const childLi = buildNode(child.node);
        const role = document.createElement('span');
        role.className = 'ast-role';
        role.textContent = `[${child.role}] `;
        childLi.insertBefore(role, childLi.firstChild);
        ul.appendChild(childLi);
      });
      details.appendChild(ul);
    }

    li.appendChild(details);
    return li;
  }

  const rootUl = document.createElement('ul');
  rootUl.className = 'ast-root';
  rootUl.appendChild(buildNode(ast));
  container.appendChild(rootUl);
  counter.textContent = total;
}

// Módulo 6: Renderizado del Análisis Semántico
function renderSemantic(semantic) {
  const status = document.getElementById('semanticResult');
  const tbody = document.getElementById('semanticTableBody');
  const counter = document.getElementById('semanticCount');
  if (!status || !tbody || !counter) return;

  status.className = 'syntax-result';
  tbody.innerHTML = '';

  if (!semantic || semantic.executed === false) {
    status.classList.add('syntax-skipped');
    const label = (semantic && semantic.status) || 'ANÁLISIS SEMÁNTICO NO EJECUTADO';
    status.textContent = `${label}: corrige primero los errores léxicos o sintácticos.`;
    counter.textContent = '—';
    tbody.innerHTML = '<tr><td colspan="5" class="empty-cell">Sin análisis semántico.</td></tr>';
    return;
  }

  const errors = Array.isArray(semantic.errors) ? semantic.errors : [];
  counter.textContent = errors.length;

  if (semantic.valid) {
    status.classList.add('syntax-accepted');
    const label = semantic.status || 'PROGRAMA SEMÁNTICAMENTE VÁLIDO';
    status.textContent = `✓ ${label}`;
    tbody.innerHTML = '<tr><td colspan="5" class="empty-cell">✓ Sin errores semánticos.</td></tr>';
    return;
  }

  status.classList.add('syntax-rejected');
  const label = semantic.status || 'PROGRAMA SEMÁNTICAMENTE INVÁLIDO';
  status.textContent = `✗ ${label} (${errors.length} ${errors.length === 1 ? 'error' : 'errores'}).`;

  if (errors.length === 0) {
    tbody.innerHTML = '<tr><td colspan="5" class="empty-cell">El analizador semántico no reportó detalles.</td></tr>';
    return;
  }

  errors.forEach(e => {
    const tr = document.createElement('tr');

    const tdLine = document.createElement('td');
    tdLine.textContent = e.line;

    const tdCol = document.createElement('td');
    tdCol.textContent = e.col;

    const tdType = document.createElement('td');
    const strong = document.createElement('strong');
    strong.textContent = e.errorType;
    tdType.appendChild(strong);

    const tdSymbol = document.createElement('td');
    const code = document.createElement('code');
    code.textContent = e.symbol || '—';
    tdSymbol.appendChild(code);

    const tdMessage = document.createElement('td');
    tdMessage.textContent = e.message;

    tr.appendChild(tdLine);
    tr.appendChild(tdCol);
    tr.appendChild(tdType);
    tr.appendChild(tdSymbol);
    tr.appendChild(tdMessage);
    tbody.appendChild(tr);
  });
}