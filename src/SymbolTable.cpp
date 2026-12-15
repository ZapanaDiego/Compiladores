#include "SymbolTable.h"
#include <fstream>

int SymbolTable::insertOrGet(const std::string& lexeme) {
    auto it = symbols_map.find(lexeme);
    if (it != symbols_map.end()) {
        return it->second;
    }
    int index = static_cast<int>(symbols_list.size());
    symbols_list.push_back(lexeme);
    symbols_map[lexeme] = index;
    return index;
}

bool SymbolTable::exportToFile(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) {
        return false;
    }
    out << "Posición\tIdentificador\n";
    for (size_t i = 0; i < symbols_list.size(); ++i) {
        out << i << "\t\t" << symbols_list[i] << "\n";
    }
    return out.good();
}

std::string SymbolTable::to_json() const {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < symbols_list.size(); ++i) {
        if (i > 0) oss << ",";
        oss << "{\"pos\":" << i << ",\"id\":\"" << symbols_list[i] << "\"}";
    }
    oss << "]";
    return oss.str();
}

std::string SemanticSymbolTable::escape_json(const std::string& s) {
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

bool SemanticSymbolTable::addTS(const std::string& name,
                                const std::string& type,
                                std::int64_t width,
                                std::int64_t offset,
                                const std::string& context,
                                const std::string& category,
                                int line,
                                const std::vector<std::string>& paramTypes) {
    if (existsInContext(name, context)) {
        return false;
    }
    SymbolEntry entry;
    entry.name = name;
    entry.type = type;
    entry.width = width;
    entry.offset = offset;
    entry.context = context;
    entry.category = category;
    entry.line = line;
    entry.paramTypes = paramTypes;
    entries_.push_back(entry);
    return true;
}

bool SemanticSymbolTable::existsInContext(const std::string& name,
                                          const std::string& context) const {
    return lookupInContext(name, context) != nullptr;
}

const SymbolEntry* SemanticSymbolTable::lookupInContext(const std::string& name,
                                                        const std::string& context) const {
    for (const auto& entry : entries_) {
        if (entry.name == name && entry.context == context) {
            return &entry;
        }
    }
    return nullptr;
}

const SymbolEntry* SemanticSymbolTable::lookup(const std::string& name,
                                               const std::string& context) const {
    if (const SymbolEntry* local = lookupInContext(name, context)) {
        return local;
    }
    if (context != "global") {
        return lookupInContext(name, "global");
    }
    return nullptr;
}

const SymbolEntry* SemanticSymbolTable::lookupFunction(const std::string& name) const {
    for (const auto& entry : entries_) {
        if (entry.name == name && entry.category == "funcion") {
            return &entry;
        }
    }
    return nullptr;
}

const std::vector<SymbolEntry>& SemanticSymbolTable::entries() const {
    return entries_;
}

void SemanticSymbolTable::clear() {
    entries_.clear();
}

bool SemanticSymbolTable::exportSemanticToFile(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) {
        return false;
    }
    out << "Nombre\tTipo\tAncho\tOffset\tContexto\tCategoría\n";
    for (const auto& e : entries_) {
        out << e.name << "\t"
            << e.type << "\t"
            << e.width << "\t"
            << e.offset << "\t"
            << e.context << "\t"
            << e.category << "\n";
    }
    return out.good();
}

std::string SemanticSymbolTable::to_semantic_json() const {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < entries_.size(); ++i) {
        if (i > 0) oss << ",";
        const auto& e = entries_[i];
        oss << "{\"name\":\"" << escape_json(e.name)
            << "\",\"type\":\"" << escape_json(e.type)
            << "\",\"width\":" << e.width
            << ",\"offset\":" << e.offset
            << ",\"context\":\"" << escape_json(e.context)
            << "\",\"category\":\"" << escape_json(e.category) << "\"}";
    }
    oss << "]";
    return oss.str();
}
