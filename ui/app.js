// Bridge de comunicación con C++
window.analyzeCode = function(code) {
  return new Promise((resolve) => {
    window.showResults = function(jsonStr) {
      resolve(jsonStr);
    };
    if (window.webkit && window.webkit.messageHandlers && window.webkit.messageHandlers.ipc) {
      window.webkit.messageHandlers.ipc.postMessage(code);
    } else {
      resolve(JSON.stringify({
        tokens: [],
        symbols: [],
        errors: [{
          line: 1,
          col: 1,
          lexeme: "",
          message: "El puente WebKit no está disponible."
        }]
      }));
    }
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
const lineColCounter = document.getElementById('lineColCounter');

editor.addEventListener('keyup', updateCursorPos);
editor.addEventListener('input', updateCursorPos);
editor.addEventListener('click', updateCursorPos);

function updateCursorPos() {
  const text = editor.value.substring(0, editor.selectionStart);
  const lines = text.split('\n');
  const line = lines.length;
  const col = lines[lines.length - 1].length + 1;
  lineColCounter.textContent = `L: ${line} | C: ${col}`;
}

// Colección de pruebas disponibles correspondientes a tests/
const testSamples = {
  basic: `// ==========================================
// Prueba Básica: Expresiones Aritméticas y Variables
// ==========================================
void main() {
    int valorA = 10;
    int valorB = 25;
    float total = valorA + valorB * 2.5;
    println("Calculo finalizado exitosamente");
    return;
}`,
  complete: `// ==========================================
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
  errors: `// ==========================================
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
  edge_cases: `// ==========================================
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
}`
};

// Cargar prueba seleccionada desde el desplegable
function loadSelectedSample() {
  const select = document.getElementById('sampleSelect');
  const selectedKey = select.value;
  if (testSamples[selectedKey]) {
    editor.value = testSamples[selectedKey];
    resetResults();
    updateCursorPos();
    editor.focus();
  }
}

document.getElementById('clearButton').addEventListener('click', () => {
  editor.value = '';
  document.getElementById('sampleSelect').value = '';
  resetResults();
  updateCursorPos();
  setAnalysisStatus('Listo');
  editor.focus();
});

// Ejecución del análisis y renderizado modular
async function executeAnalysis() {
  const code = editor.value;
  if (!code.trim()) {
    setAnalysisStatus('Ingrese código');
    editor.focus();
    return;
  }

  setAnalysisStatus('Analizando...');
  try {
    const rawResponse = await window.analyzeCode(code);
    const data = JSON.parse(rawResponse);

    renderTokens(data.tokens || []);
    renderSymbolTable(data.symbols || []);
    renderErrors(data.errors || []);
    setAnalysisStatus((data.errors || []).length === 0 ? 'Análisis completado' : 'Errores detectados');
  } catch (err) {
    setAnalysisStatus('Error de comunicación');
    console.error('Error al procesar la comunicación con C++:', err);
  }
}

// Módulo 1: Renderizado de Tokenss
function renderTokens(tokens) {
  const container = document.getElementById('tokensContainer');
  document.getElementById('tokenCount').textContent = tokens.length;
  container.innerHTML = '';

  if (tokens.length === 0) {
    const empty = document.createElement('div');
    empty.className = 'empty-state';
    empty.textContent = 'No se reconocieron tokens.';
    container.appendChild(empty);
    return;
  }

  tokens.forEach(t => {
    const tag = document.createElement('div');
    const isID = t.type === 'ID';
    const isNum = t.type === 'NUM_INT' || t.type === 'NUM_DEC';
    const isKw = ['INT','FLOAT','CHAR','BOOLEAN','VOID','BOOL_LIT','CHAR_LIT','IF','ELSE','FOR','WHILE','SCANF','PRINTLN','MAIN','RETURN','FUNC'].includes(t.type);
    const isOp = ['=', '+', '-', '*', '/', '%', '&&', '||', '!', 'COMP'].includes(t.type);
    const isSym = ['(', ')', '[', ']', '{', '}', ',', ';'].includes(t.type);
    const isStr = t.type === 'TEXTO';
    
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

// Módulo 2: Renderizado de Tabla de Símbolos
function renderSymbolTable(symbols) {
  const tbody = document.getElementById('symbolTableBody');
  document.getElementById('symbolCount').textContent = symbols.length;
  tbody.innerHTML = '';

  if (symbols.length === 0) {
    tbody.innerHTML = '<tr><td colspan="2" class="empty-cell">No hay identificadores.</td></tr>';
    return;
  }

  symbols.forEach(s => {
    const row = document.createElement('tr');
    const position = document.createElement('td');
    const identifier = document.createElement('td');
    const strong = document.createElement('strong');
    const code = document.createElement('code');
    strong.textContent = s.pos;
    code.textContent = s.id;
    position.appendChild(strong);
    identifier.appendChild(code);
    row.append(position, identifier);
    tbody.appendChild(row);
  });
}

// Módulo 3: Renderizado de Errores Léxicos
function renderErrors(errors) {
  const tbody = document.getElementById('errorsTableBody');
  document.getElementById('errorCount').textContent = errors.length;
  tbody.innerHTML = '';

  if (errors.length === 0) {
    const row = document.createElement('tr');
    const cell = document.createElement('td');
    cell.colSpan = 4;
    cell.className = 'empty-cell';
    cell.textContent = '✓ Sin errores léxicos.';
    row.appendChild(cell);
    tbody.appendChild(row);
    return;
  }

  errors.forEach(e => {
    const row = document.createElement('tr');
    const line = document.createElement('td');
    const col = document.createElement('td');
    const lexemeCell = document.createElement('td');
    const result = document.createElement('td');
    const lexeme = document.createElement('code');
    const resultText = document.createElement('strong');
    line.textContent = e.line;
    col.textContent = e.col;
    lexeme.textContent = e.lexeme || '—';
    lexeme.title = e.message || '';
    resultText.textContent = 'ERROR_LEXICO';
    lexemeCell.appendChild(lexeme);
    result.appendChild(resultText);
    row.append(line, col, lexemeCell, result);
    tbody.appendChild(row);
  });
}

function setAnalysisStatus(text) {
  const status = document.getElementById('analysisStatus');
  status.textContent = text;
  status.className = `analysis-status ${text === 'Errores detectados' ? 'status-error' : ''}`;
}

function resetResults() {
  document.getElementById('tokenCount').textContent = '0';
  document.getElementById('symbolCount').textContent = '0';
  document.getElementById('errorCount').textContent = '0';
  document.getElementById('tokensContainer').replaceChildren();
  const emptyTokens = document.createElement('div');
  emptyTokens.className = 'empty-state';
  emptyTokens.textContent = 'Ejecuta el análisis para generar los tokens.';
  document.getElementById('tokensContainer').appendChild(emptyTokens);
  document.getElementById('symbolTableBody').innerHTML =
    '<tr><td colspan="2" class="empty-cell">No hay identificadores registrados.</td></tr>';
  document.getElementById('errorsTableBody').innerHTML =
    '<tr><td colspan="4" class="empty-cell">Sin errores léxicos detectados.</td></tr>';
}