#include "SemanticAnalyzer.h"

#include <cstdlib>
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
            int val = std::atoi(child.node->value.c_str());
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
        info.width = dim * info.width;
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

    result.executed = true;
    result.valid = errors_.empty();
    result.errors = errors_;
    result.symbolTable = symbolTable_;
    return result;
}
