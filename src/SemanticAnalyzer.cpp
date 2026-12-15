#include "SemanticAnalyzer.h"

#include <charconv>
#include <limits>
#include <sstream>

namespace {

std::string escape_json(const std::string& s) {
    std::string result;
    result.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '\"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n";  break;
            case '\r': result += "\\r";  break;
            case '\t': result += "\\t";  break;
            default:   result += c;      break;
        }
    }
    return result;
}

void collectDimensions(const ASTNodePtr& node, std::vector<int>& dims) {
    if (!node) {
        return;
    }
    for (const auto& child : node->children) {
        if (child.role == "dimension" && child.node &&
            child.node->kind == ASTKind::Dimension) {
            const auto& raw = child.node->value;
            int val = 0;
            const auto parsed = std::from_chars(raw.data(), raw.data() + raw.size(), val);
            if (parsed.ec != std::errc{} || parsed.ptr != raw.data() + raw.size()) val = -1;
            dims.push_back(val);
        }
    }
}

} // namespace

std::string SemanticError::to_json() const {
    std::ostringstream oss;
    oss << "{\"line\":" << line
        << ",\"col\":" << col
        << ",\"errorType\":\"" << escape_json(errorType)
        << "\",\"symbol\":\"" << escape_json(symbol)
        << "\",\"message\":\"" << escape_json(message) << "\"}";
    return oss.str();
}

std::string SemanticError::to_line() const {
    std::ostringstream oss;
    oss << "Línea " << line << " [" << errorType << "]";
    if (!symbol.empty()) {
        oss << " (" << symbol << ")";
    }
    oss << ": " << message;
    return oss.str();
}

std::string SemanticResult::statusText() const {
    if (!executed) {
        return "ANÁLISIS SEMÁNTICO NO EJECUTADO";
    }
    return valid ? "PROGRAMA SEMÁNTICAMENTE VÁLIDO"
                 : "PROGRAMA SEMÁNTICAMENTE INVÁLIDO";
}

std::string SemanticResult::to_json() const {
    std::ostringstream oss;
    oss << "{\"executed\":" << (executed ? "true" : "false")
        << ",\"valid\":" << (valid ? "true" : "false")
        << ",\"status\":\"" << escape_json(statusText())
        << "\",\"errors\":[";
    for (std::size_t i = 0; i < errors.size(); ++i) {
        if (i > 0) oss << ",";
        oss << errors[i].to_json();
    }
    oss << "]}";
    return oss.str();
}

int SemanticAnalyzer::baseTypeWidth(const std::string& baseType) {
    // Tamaños fijos definidos por la especificación (sin usar sizeof).
    if (baseType == "char") return 1;
    if (baseType == "boolean") return 1;
    if (baseType == "int") return 4;
    if (baseType == "float") return 8;
    if (baseType == "void") return 0;
    return 0;
}

TypeInfo SemanticAnalyzer::buildArrayType(const std::string& baseType,
                                          const std::vector<int>& dimensions) {
    TypeInfo info;
    info.type = baseType;
    info.width = baseTypeWidth(baseType);

    // Construcción de derecha a izquierda (regla 3.4):
    // array(num_int, DIM1.type) y width = num_int * DIM1.width.
    for (auto it = dimensions.rbegin(); it != dimensions.rend(); ++it) {
        int dim = *it;
        info.type = "array(" + std::to_string(dim) + ", " + info.type + ")";
        if (dim <= 0 || info.width > std::numeric_limits<std::int64_t>::max() / dim)
            return TypeInfo{"error", -1};
        info.width *= dim;
    }
    return info;
}

TypeInfo SemanticAnalyzer::resolveTypeFromAST(const ASTNodePtr& typeNode,
                                              const ASTNodePtr& extraDimsNode) {
    if (!typeNode) {
        return TypeInfo{"error", 0};
    }

    std::vector<int> dims;
    collectDimensions(typeNode, dims);
    collectDimensions(extraDimsNode, dims);
    return buildArrayType(typeNode->value, dims);
}

bool SemanticAnalyzer::isArrayType(const std::string& type) {
    return type.rfind("array(", 0) == 0 && !type.empty() && type.back() == ')';
}

std::string SemanticAnalyzer::arrayElementType(const std::string& arrayType) {
    if (!isArrayType(arrayType)) {
        return "";
    }
    std::size_t comma = arrayType.find(',');
    if (comma == std::string::npos || comma + 1 >= arrayType.size() - 1) {
        return "";
    }
    std::size_t start = comma + 1;
    while (start < arrayType.size() - 1 && arrayType[start] == ' ') {
        ++start;
    }
    return arrayType.substr(start, arrayType.size() - 1 - start);
}

bool SemanticAnalyzer::isNumericType(const std::string& type) {
    return type == "int" || type == "float";
}

bool SemanticAnalyzer::isErrorType(const std::string& type) {
    return type.empty() || type == "error";
}

bool SemanticAnalyzer::isAssignable(const std::string& targetType,
                                    const std::string& valueType) {
    if (isErrorType(targetType) || isErrorType(valueType)) {
        return true;
    }
    if (targetType == valueType) {
        return true;
    }
    // Promoción implícita permitida: int -> float (float -> int rechazada).
    if (targetType == "float" && valueType == "int") {
        return true;
    }
    return false;
}

bool SemanticAnalyzer::isComparable(const std::string& leftType,
                                    const std::string& rightType,
                                    const std::string& op) {
    if (isErrorType(leftType) || isErrorType(rightType)) {
        return true;
    }
    if (isNumericType(leftType) && isNumericType(rightType)) {
        return true;
    }
    if (op == "==" || op == "!=") {
        return leftType == rightType && !isArrayType(leftType) &&
               leftType != "void";
    }
    // Operadores de orden (<, <=, >, >=): numéricos o char con char.
    if (leftType == "char" && rightType == "char") {
        return true;
    }
    return false;
}

std::string SemanticAnalyzer::promoteNumeric(const std::string& leftType,
                                             const std::string& rightType) {
    if (isErrorType(leftType) || isErrorType(rightType)) {
        return "error";
    }
    if (leftType == "float" || rightType == "float") {
        return "float";
    }
    return "int";
}

void SemanticAnalyzer::reportError(int line, int col,
                                   const std::string& errorType,
                                   const std::string& symbol,
                                   const std::string& message) {
    errors_.push_back(SemanticError{line, col, errorType, symbol, message});
}

void SemanticAnalyzer::reportError(const ASTNodePtr& node,
                                   const std::string& errorType,
                                   const std::string& symbol,
                                   const std::string& message) {
    int line = node ? node->token.line : 0;
    int col = node ? node->token.col : 0;
    reportError(line, col, errorType, symbol, message);
}

ASTNodePtr SemanticAnalyzer::findChild(const ASTNodePtr& node,
                                       const std::string& role) {
    if (!node) {
        return nullptr;
    }
    for (const auto& child : node->children) {
        if (child.role == role) {
            return child.node;
        }
    }
    return nullptr;
}

std::vector<ASTNodePtr> SemanticAnalyzer::findChildren(const ASTNodePtr& node,
                                                       const std::string& role) {
    std::vector<ASTNodePtr> result;
    if (!node) {
        return result;
    }
    for (const auto& child : node->children) {
        if (child.role == role && child.node) {
            result.push_back(child.node);
        }
    }
    return result;
}

void SemanticAnalyzer::registerFunctionSignature(
    const ASTNodePtr& fnNode,
    std::vector<bool>& validFunctions,
    std::size_t index) {
    if (!fnNode) {
        return;
    }
    const std::string& fnName = fnNode->value;
    ASTNodePtr retTypeNode = findChild(fnNode, "returnType");
    TypeInfo retInfo = resolveTypeFromAST(retTypeNode);
    if (retInfo.width < 0)
        reportError(fnNode, "Dimensión inválida", fnName, "Tipo de retorno fuera de rango.");

    std::vector<std::string> paramTypes;
    for (const auto& param : findChildren(fnNode, "param")) {
        ASTNodePtr pTypeNode = findChild(param, "type");
        TypeInfo pInfo = resolveTypeFromAST(pTypeNode, param);
        paramTypes.push_back(pInfo.type);
    }

    if (const SymbolEntry* existing = symbolTable_.lookupInContext(fnName, "global")) {
        reportError(fnNode, "Redeclaración", fnName,
                    "La función '" + fnName +
                        "' ya fue declarada en el ámbito global (línea " +
                        std::to_string(existing->line) + ").");
        validFunctions[index] = false;
        return;
    }

    symbolTable_.addTS(fnName, retInfo.type, 0, 0, "global", "funcion",
                       fnNode->token.line, paramTypes);
    validFunctions[index] = true;
}

void SemanticAnalyzer::analyzeFunction(const ASTNodePtr& fnNode) {
    if (!fnNode) {
        return;
    }
    currentContext_ = fnNode->value;
    currentOffset_ = 0;

    ASTNodePtr retTypeNode = findChild(fnNode, "returnType");
    currentReturnType_ = resolveTypeFromAST(retTypeNode).type;

    // Registrar parámetros en el contexto de la función (offset inicia en 0).
    for (const auto& param : findChildren(fnNode, "param")) {
        const std::string& paramName = param->value;
        ASTNodePtr pTypeNode = findChild(param, "type");
        TypeInfo pInfo = resolveTypeFromAST(pTypeNode, param);

        if (const SymbolEntry* existing =
                symbolTable_.lookupInContext(paramName, currentContext_)) {
            reportError(param, "Redeclaración", paramName,
                        "El parámetro '" + paramName +
                            "' ya fue declarado en el contexto '" +
                            currentContext_ + "' (línea " +
                            std::to_string(existing->line) + ").");
            continue;
        }

        if (pInfo.width < 0 || pInfo.width > std::numeric_limits<std::int64_t>::max() - currentOffset_) {
            reportError(param, "Dimensión inválida", paramName,
                        "Dimensión no positiva o tamaño fuera del rango admitido.");
            continue;
        }
        symbolTable_.addTS(paramName, pInfo.type, pInfo.width, currentOffset_,
                           currentContext_, "parametro", param->token.line);
        currentOffset_ += pInfo.width;
    }

    analyzeBlock(findChild(fnNode, "body"));
}

void SemanticAnalyzer::analyzeMain(const ASTNodePtr& mainNode) {
    if (!mainNode) {
        return;
    }
    currentContext_ = "main";
    currentReturnType_ = "void";
    currentOffset_ = 0;

    analyzeBlock(findChild(mainNode, "body"));
}

void SemanticAnalyzer::analyzeBlock(const ASTNodePtr& blockNode) {
    if (!blockNode) {
        return;
    }

    for (const auto& decl : findChildren(blockNode, "declaration")) {
        analyzeVarDecl(decl);
    }

    for (const auto& cmd : findChildren(blockNode, "command")) {
        analyzeCommand(cmd);
    }
}

void SemanticAnalyzer::analyzeVarDecl(const ASTNodePtr& varDeclNode) {
    if (!varDeclNode) {
        return;
    }
    ASTNodePtr typeNode = findChild(varDeclNode, "type");
    for (const auto& decl : findChildren(varDeclNode, "declarator")) {
        const std::string& varName = decl->value;
        TypeInfo varInfo = resolveTypeFromAST(typeNode, decl);

        if (varInfo.width < 0 || varInfo.width > std::numeric_limits<std::int64_t>::max() - currentOffset_) {
            reportError(decl, "Dimensión inválida", varName,
                        "Dimensión no positiva o tamaño fuera del rango admitido.");
            continue;
        }

        if (const SymbolEntry* existing =
                symbolTable_.lookupInContext(varName, currentContext_)) {
            reportError(decl, "Redeclaración", varName,
                        "La variable '" + varName +
                            "' ya fue declarada en el contexto '" +
                            currentContext_ + "' (línea " +
                            std::to_string(existing->line) + ").");
            continue;
        }

        symbolTable_.addTS(varName, varInfo.type, varInfo.width, currentOffset_,
                           currentContext_, "variable", decl->token.line);
        currentOffset_ += varInfo.width;
    }
}

void SemanticAnalyzer::analyzeRead(const ASTNodePtr& readNode) {
    if (!readNode) {
        return;
    }
    for (const auto& term : findChildren(readNode, "term")) {
        analyzeExpression(term);
    }
}

void SemanticAnalyzer::analyzeWrite(const ASTNodePtr& writeNode) {
    if (!writeNode) {
        return;
    }
    for (const auto& term : findChildren(writeNode, "term")) {
        analyzeExpression(term);
    }
}

std::string SemanticAnalyzer::analyzeIdentifier(const ASTNodePtr& idNode) {
    if (!idNode) {
        return "error";
    }
    const std::string& name = idNode->value;
    const SymbolEntry* entry = symbolTable_.lookup(name, currentContext_);
    if (!entry) {
        reportError(idNode, "Variable no declarada", name,
                    "El identificador '" + name +
                        "' no ha sido declarado en el contexto '" +
                        currentContext_ + "'.");
        return "error";
    }
    if (entry->category == "funcion") {
        reportError(idNode, "Uso inválido de función", name,
                    "El identificador '" + name +
                        "' corresponde a una función y no puede usarse como variable.");
        return "error";
    }
    return entry->type;
}

std::string SemanticAnalyzer::analyzeIndex(const ASTNodePtr& indexNode) {
    if (!indexNode) {
        return "error";
    }
    ASTNodePtr baseNode = findChild(indexNode, "base");
    ASTNodePtr idxNode = findChild(indexNode, "index");

    std::string baseType = analyzeExpression(baseNode);
    std::string idxType = analyzeExpression(idxNode);

    // Regla S8: el índice de un arreglo debe ser de tipo int.
    if (!isErrorType(idxType) && idxType != "int") {
        reportError(idxNode ? idxNode : indexNode, "Índice de arreglo inválido",
                    "[]",
                    "El índice de acceso a arreglo debe ser de tipo 'int', se encontró '" +
                        idxType + "'.");
    }

    if (isErrorType(baseType)) {
        return "error";
    }

    // Regla S8: la base indexada debe ser de tipo array(...).
    if (!isArrayType(baseType)) {
        std::string sym = (baseNode && !baseNode->value.empty())
                              ? baseNode->value
                              : "[]";
        reportError(indexNode, "Indexación inválida", sym,
                    "No se puede indexar un valor de tipo '" + baseType +
                        "' porque no es un arreglo.");
        return "error";
    }

    return arrayElementType(baseType);
}

std::string SemanticAnalyzer::analyzeUnary(const ASTNodePtr& unaryNode) {
    if (!unaryNode) {
        return "error";
    }
    const std::string& op = unaryNode->value;
    ASTNodePtr operand = findChild(unaryNode, "operand");
    std::string opType = analyzeExpression(operand);

    if (op == "!") {
        // Regla S5: negación lógica requiere operando boolean y retorna boolean.
        if (!isErrorType(opType) && opType != "boolean") {
            reportError(unaryNode, "Operación lógica inválida", op,
                        "El operador lógico '!' requiere un operando de tipo 'boolean', se encontró '" +
                            opType + "'.");
        }
        return "boolean";
    }

    if (op == "+" || op == "-") {
        // Regla S4: signo unario requiere operando numérico (int o float).
        if (isErrorType(opType)) {
            return "error";
        }
        if (!isNumericType(opType)) {
            reportError(unaryNode, "Operación aritmética inválida", op,
                        "El operador unario '" + op +
                            "' requiere un operando numérico ('int' o 'float'), se encontró '" +
                            opType + "'.");
            return "error";
        }
        return opType;
    }

    return "error";
}

std::string SemanticAnalyzer::analyzeBinary(const ASTNodePtr& binaryNode) {
    if (!binaryNode) {
        return "error";
    }
    const std::string& op = binaryNode->value;
    ASTNodePtr left = findChild(binaryNode, "left");
    ASTNodePtr right = findChild(binaryNode, "right");
    std::string leftType = analyzeExpression(left);
    std::string rightType = analyzeExpression(right);

    // Regla S5: operadores lógicos (&&, ||) requieren boolean y retornan boolean.
    if (op == "&&" || op == "||") {
        bool leftOk = isErrorType(leftType) || leftType == "boolean";
        bool rightOk = isErrorType(rightType) || rightType == "boolean";
        if (!leftOk || !rightOk) {
            reportError(binaryNode, "Operación lógica inválida", op,
                        "El operador lógico '" + op +
                            "' requiere operandos de tipo 'boolean', se encontró '" +
                            leftType + "' y '" + rightType + "'.");
        }
        return "boolean";
    }

    // Regla S6: operadores relacionales (<, <=, >, >=, ==, !=) retornan boolean.
    if (op == "<" || op == "<=" || op == ">" || op == ">=" ||
        op == "==" || op == "!=") {
        if (!isComparable(leftType, rightType, op)) {
            reportError(binaryNode, "Comparación inválida", op,
                        "El operador relacional '" + op +
                            "' no es compatible con los tipos '" + leftType +
                            "' y '" + rightType + "'.");
        }
        return "boolean";
    }

    // Regla S4: módulo (%) requiere operandos enteros (int).
    if (op == "%") {
        if (isErrorType(leftType) || isErrorType(rightType)) {
            return "error";
        }
        if (leftType != "int" || rightType != "int") {
            reportError(binaryNode, "Operación aritmética inválida", op,
                        "El operador módulo '%' requiere operandos de tipo 'int', se encontró '" +
                            leftType + "' y '" + rightType + "'.");
            return "error";
        }
        return "int";
    }

    // Regla S4: operadores aritméticos (+, -, *, /) requieren numéricos (int/float).
    if (op == "+" || op == "-" || op == "*" || op == "/") {
        if (isErrorType(leftType) || isErrorType(rightType)) {
            return "error";
        }
        if (!isNumericType(leftType) || !isNumericType(rightType)) {
            reportError(binaryNode, "Operación aritmética inválida", op,
                        "El operador aritmético '" + op +
                            "' requiere operandos numéricos ('int' o 'float'), se encontró '" +
                            leftType + "' y '" + rightType + "'.");
            return "error";
        }
        return promoteNumeric(leftType, rightType);
    }

    return "error";
}

std::string SemanticAnalyzer::analyzeExpression(const ASTNodePtr& exprNode) {
    if (!exprNode) {
        return "error";
    }

    switch (exprNode->kind) {
        case ASTKind::Literal:
            if (exprNode->valueType == "num_int") return "int";
            if (exprNode->valueType == "num_dec") return "float";
            if (exprNode->valueType == "boolean") return "boolean";
            if (exprNode->valueType == "char") return "char";
            if (exprNode->valueType == "texto") return "texto";
            return "error";

        case ASTKind::Identifier:
            return analyzeIdentifier(exprNode);

        case ASTKind::Index:
            return analyzeIndex(exprNode);

        case ASTKind::Unary:
            return analyzeUnary(exprNode);

        case ASTKind::Binary:
            return analyzeBinary(exprNode);

        case ASTKind::Call:
            return analyzeCall(exprNode);

        default:
            return "error";
    }
}

std::string SemanticAnalyzer::analyzeCall(const ASTNodePtr& callNode) {
    if (!callNode) {
        return "error";
    }
    const std::string& fnName = callNode->value;
    auto argNodes = findChildren(callNode, "argument");

    // Evaluar todos los argumentos primero para detectar errores internos (recuperación).
    std::vector<std::string> argTypes;
    argTypes.reserve(argNodes.size());
    for (const auto& arg : argNodes) {
        argTypes.push_back(analyzeExpression(arg));
    }

    // Regla S9: la función debe existir.
    const SymbolEntry* fn = symbolTable_.lookupFunction(fnName);
    if (!fn) {
        reportError(callNode, "Función no declarada", fnName,
                    "La función '" + fnName + "' no ha sido declarada.");
        return "error";
    }

    // Regla S9: cantidad de argumentos debe coincidir con parámetros.
    if (argTypes.size() != fn->paramTypes.size()) {
        reportError(callNode, "Llamada a función inválida", fnName,
                    "La función '" + fnName + "' espera " +
                        std::to_string(fn->paramTypes.size()) +
                        " argumento(s), pero se proporcionaron " +
                        std::to_string(argTypes.size()) + ".");
    }

    // Regla S9: tipo de cada argumento compatible con el parámetro (int -> float ok).
    std::size_t count = argTypes.size() < fn->paramTypes.size()
                            ? argTypes.size()
                            : fn->paramTypes.size();
    for (std::size_t i = 0; i < count; ++i) {
        if (!isAssignable(fn->paramTypes[i], argTypes[i])) {
            reportError(argNodes[i], "Llamada a función inválida", fnName,
                        "El argumento #" + std::to_string(i + 1) +
                            " de la función '" + fnName + "' espera tipo '" +
                            fn->paramTypes[i] + "', pero se encontró '" +
                            argTypes[i] + "'.");
        }
    }

    return fn->type;
}

void SemanticAnalyzer::analyzeAssign(const ASTNodePtr& assignNode) {
    if (!assignNode) {
        return;
    }
    ASTNodePtr target = findChild(assignNode, "target");
    ASTNodePtr value = findChild(assignNode, "value");
    std::string targetType = analyzeExpression(target);
    std::string valueType = analyzeExpression(value);

    if (isErrorType(targetType) || isErrorType(valueType)) {
        return;
    }

    std::string sym = (target && !target->value.empty()) ? target->value : "=";
    if (valueType == "void") {
        reportError(assignNode, "Incompatibilidad de tipos", sym,
                    "No se puede asignar el resultado de una función 'void' a '" +
                        sym + "' de tipo '" + targetType + "'.");
        return;
    }

    // Regla S3: compatibilidad en asignaciones (int -> float ok; float -> int y texto -> int rechazadas).
    if (!isAssignable(targetType, valueType)) {
        reportError(assignNode, "Incompatibilidad de tipos", sym,
                    "No se puede asignar un valor de tipo '" + valueType +
                        "' a '" + sym + "' de tipo '" + targetType + "'.");
    }
}

void SemanticAnalyzer::analyzeIf(const ASTNodePtr& ifNode) {
    if (!ifNode) {
        return;
    }
    ASTNodePtr cond = findChild(ifNode, "condition");
    std::string condType = analyzeExpression(cond);

    // Regla S7: la condición de if debe ser boolean.
    if (!isErrorType(condType) && condType != "boolean") {
        reportError(cond ? cond : ifNode, "Condición inválida", "if",
                    "La condición de 'if' debe ser de tipo 'boolean', se encontró '" +
                        condType + "'.");
    }

    analyzeBlock(findChild(ifNode, "then"));
    analyzeBlock(findChild(ifNode, "else"));
}

void SemanticAnalyzer::analyzeWhile(const ASTNodePtr& whileNode) {
    if (!whileNode) {
        return;
    }
    ASTNodePtr cond = findChild(whileNode, "condition");
    std::string condType = analyzeExpression(cond);

    // Regla S7: la condición de while debe ser boolean.
    if (!isErrorType(condType) && condType != "boolean") {
        reportError(cond ? cond : whileNode, "Condición inválida", "while",
                    "La condición de 'while' debe ser de tipo 'boolean', se encontró '" +
                        condType + "'.");
    }

    analyzeBlock(findChild(whileNode, "body"));
}

void SemanticAnalyzer::analyzeReturn(const ASTNodePtr& returnNode) {
    if (!returnNode) {
        return;
    }
    ASTNodePtr valNode = findChild(returnNode, "value");

    // Regla S10: compatibilidad del return con el tipo de retorno de la función actual.
    if (currentReturnType_ == "void") {
        if (valNode) {
            analyzeExpression(valNode);
            reportError(returnNode, "Tipo de retorno inválido", "return",
                        "Una función 'void' (contexto '" + currentContext_ +
                            "') no puede retornar una expresión.");
        }
        return;
    }

    if (!valNode) {
        reportError(returnNode, "Tipo de retorno inválido", "return",
                    "La función '" + currentContext_ +
                        "' debe retornar un valor de tipo '" +
                        currentReturnType_ +
                        "', pero se encontró 'return;' vacío.");
        return;
    }

    std::string valType = analyzeExpression(valNode);
    if (!isErrorType(valType) && !isAssignable(currentReturnType_, valType)) {
        reportError(returnNode, "Tipo de retorno inválido", "return",
                    "La función '" + currentContext_ +
                        "' debe retornar tipo '" + currentReturnType_ +
                        "', pero se encontró '" + valType + "'.");
    }
}

void SemanticAnalyzer::analyzeCommand(const ASTNodePtr& cmdNode) {
    if (!cmdNode) {
        return;
    }
    switch (cmdNode->kind) {
        case ASTKind::Read:
            analyzeRead(cmdNode);
            break;
        case ASTKind::Write:
            analyzeWrite(cmdNode);
            break;
        case ASTKind::Assign:
            analyzeAssign(cmdNode);
            break;
        case ASTKind::If:
            analyzeIf(cmdNode);
            break;
        case ASTKind::While:
            analyzeWhile(cmdNode);
            break;
        case ASTKind::Return:
            analyzeReturn(cmdNode);
            break;
        case ASTKind::Call:
            analyzeCall(cmdNode);
            break;
        default:
            break;
    }
}

SemanticResult SemanticAnalyzer::analyze(const ASTNodePtr& ast) {
    symbolTable_.clear();
    errors_.clear();
    currentContext_ = "global";
    currentReturnType_ = "void";
    currentOffset_ = 0;

    SemanticResult result;
    if (!ast) {
        result.executed = false;
        result.valid = false;
        return result;
    }

    auto functions = findChildren(ast, "function");
    std::vector<bool> validFunctions(functions.size(), false);

    // Primera pasada: registrar todas las firmas de funciones en "global" (S2).
    for (std::size_t i = 0; i < functions.size(); ++i) {
        registerFunctionSignature(functions[i], validFunctions, i);
    }

    // Segunda pasada: analizar parámetros y bloques de cada función válida.
    for (std::size_t i = 0; i < functions.size(); ++i) {
        if (validFunctions[i]) {
            analyzeFunction(functions[i]);
        }
    }

    // Analizar bloque principal (context = "main", offset = 0).
    analyzeMain(findChild(ast, "main"));

    result.executed = true;
    result.valid = errors_.empty();
    result.errors = errors_;
    result.symbolTable = symbolTable_;
    return result;
}
