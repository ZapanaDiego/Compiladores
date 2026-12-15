#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "AST.h"
#include "SymbolTable.h"

#include <cstdint>
#include <string>
#include <vector>

// Representa un tipo resuelto y su ancho fijo en bytes (sin usar sizeof).
struct TypeInfo {
    std::string type;
    std::int64_t width = 0;
};

// Error semántico con línea, tipo de error, identificador/operación y descripción.
struct SemanticError {
    int line = 0;
    int col = 0;
    std::string errorType;
    std::string symbol;
    std::string message;

    std::string to_json() const;
    std::string to_line() const;
};

// Resultado completo del análisis semántico.
struct SemanticResult {
    bool executed = false;
    bool valid = false;
    std::vector<SemanticError> errors;
    SemanticSymbolTable symbolTable;

    std::string statusText() const;
    std::string to_json() const;
};

// Analizador semántico para el lenguaje LP (reglas S1-S10, tipos, anchos y ámbitos).
class SemanticAnalyzer {
public:
    SemanticAnalyzer() = default;

    // Ejecuta el análisis semántico sobre el AST de un programa aceptado.
    SemanticResult analyze(const ASTNodePtr& ast);

    // Utilidades de tipos, anchos y arreglos (Secciones 3.3 y 3.4).
    static int baseTypeWidth(const std::string& baseType);
    static TypeInfo buildArrayType(const std::string& baseType,
                                   const std::vector<int>& dimensions);
    static TypeInfo resolveTypeFromAST(const ASTNodePtr& typeNode,
                                       const ASTNodePtr& extraDimsNode = nullptr);

    // Consultas y reglas de compatibilidad de tipos.
    static bool isArrayType(const std::string& type);
    static std::string arrayElementType(const std::string& arrayType);
    static bool isNumericType(const std::string& type);
    static bool isErrorType(const std::string& type);
    static bool isAssignable(const std::string& targetType,
                             const std::string& valueType);
    static bool isComparable(const std::string& leftType,
                             const std::string& rightType,
                             const std::string& op);
    static std::string promoteNumeric(const std::string& leftType,
                                      const std::string& rightType);

private:
    SemanticSymbolTable symbolTable_;
    std::vector<SemanticError> errors_;
    std::string currentContext_ = "global";
    std::string currentReturnType_ = "void";
    std::int64_t currentOffset_ = 0;

    void reportError(int line, int col, const std::string& errorType,
                     const std::string& symbol, const std::string& message);
    void reportError(const ASTNodePtr& node, const std::string& errorType,
                     const std::string& symbol, const std::string& message);

    // Recorrido de programa y declaraciones (Iteración 4: contextos, offsets, S2).
    void registerFunctionSignature(const ASTNodePtr& fnNode,
                                   std::vector<bool>& validFunctions,
                                   std::size_t index);
    void analyzeFunction(const ASTNodePtr& fnNode);
    void analyzeMain(const ASTNodePtr& mainNode);
    void analyzeBlock(const ASTNodePtr& blockNode);
    void analyzeVarDecl(const ASTNodePtr& varDeclNode);
    void analyzeCommand(const ASTNodePtr& cmdNode);
    void analyzeAssign(const ASTNodePtr& assignNode);
    void analyzeIf(const ASTNodePtr& ifNode);
    void analyzeWhile(const ASTNodePtr& whileNode);
    void analyzeReturn(const ASTNodePtr& returnNode);
    void analyzeRead(const ASTNodePtr& readNode);
    void analyzeWrite(const ASTNodePtr& writeNode);
    std::string analyzeExpression(const ASTNodePtr& exprNode);
    std::string analyzeIdentifier(const ASTNodePtr& idNode);
    std::string analyzeIndex(const ASTNodePtr& indexNode);
    std::string analyzeUnary(const ASTNodePtr& unaryNode);
    std::string analyzeBinary(const ASTNodePtr& binaryNode);
    std::string analyzeCall(const ASTNodePtr& callNode);

    static ASTNodePtr findChild(const ASTNodePtr& node, const std::string& role);
    static std::vector<ASTNodePtr> findChildren(const ASTNodePtr& node,
                                                const std::string& role);
};

#endif // SEMANTIC_ANALYZER_H
