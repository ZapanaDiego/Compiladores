#ifndef SYMBOLTABLE_H
#define SYMBOLTABLE_H

#include <sstream>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

// Tabla de símbolos léxica (mantiene <ID, pos> para tokens.txt).
class SymbolTable {
private:
    std::vector<std::string> symbols_list;
    std::unordered_map<std::string, int> symbols_map;

public:
    int insertOrGet(const std::string& lexeme);
    bool exportToFile(const std::string& filepath) const;
    std::string to_json() const;
};

// Entrada de la Tabla de Símbolos Semántica (6 campos obligatorios).
struct SymbolEntry {
    std::string name;
    std::string type;
    std::int64_t width = 0;
    std::int64_t offset = 0;
    std::string context;
    std::string category; // "variable", "parametro", "funcion"
    int line = 0;
    std::vector<std::string> paramTypes; // Solo utilizado para "funcion"
};

// Tabla de Símbolos Semántica con soporte de ámbitos (contextos) y offsets.
class SemanticSymbolTable {
private:
    std::vector<SymbolEntry> entries_;

    static std::string escape_json(const std::string& s);

public:
    // Inserta un símbolo en el contexto indicado. Devuelve false si ya existe
    // un símbolo con el mismo nombre en ese mismo contexto.
    bool addTS(const std::string& name,
               const std::string& type,
               std::int64_t width,
               std::int64_t offset,
               const std::string& context,
               const std::string& category,
               int line = 0,
               const std::vector<std::string>& paramTypes = {});

    bool existsInContext(const std::string& name, const std::string& context) const;

    // Busca primero en el contexto actual y luego en "global".
    const SymbolEntry* lookup(const std::string& name, const std::string& context) const;

    // Busca únicamente en el contexto especificado.
    const SymbolEntry* lookupInContext(const std::string& name, const std::string& context) const;

    // Busca una función declarada (categoría "funcion").
    const SymbolEntry* lookupFunction(const std::string& name) const;

    const std::vector<SymbolEntry>& entries() const;
    void clear();

    bool exportSemanticToFile(const std::string& filepath) const;
    std::string to_semantic_json() const;
};

#endif // SYMBOLTABLE_H
