#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <vector>
#include <sstream>
#include "SymbolTable.h"

enum class TokenType {
    NUM_INT, NUM_DEC, BOOL_LIT, CHAR_LIT, ID, TEXTO,
    KW_INT, KW_FLOAT, KW_CHAR, KW_BOOLEAN, KW_VOID,
    KW_IF, KW_ELSE, KW_FOR, KW_WHILE,
    KW_SCANF, KW_PRINTLN, KW_MAIN, KW_RETURN, KW_FUNC,
    ASSIGN,
    PLUS, MINUS, MULT, DIV, MOD,
    AND, OR, NOT,
    COMP,
    LPAREN, RPAREN, LBRACKET, RBRACKET, LBRACE, RBRACE, COMMA, SEMICOLON,
    UNKNOWN, END_OF_FILE
};

inline std::string tokenTypeToString(TokenType type) {
    switch(type) {
        case TokenType::NUM_INT: return "NUM_INT";
        case TokenType::NUM_DEC: return "NUM_DEC";
        case TokenType::BOOL_LIT: return "BOOL_LIT";
        case TokenType::CHAR_LIT: return "CHAR_LIT";
        case TokenType::ID: return "ID";
        case TokenType::TEXTO: return "TEXTO";
        case TokenType::KW_INT: return "INT";
        case TokenType::KW_FLOAT: return "FLOAT";
        case TokenType::KW_CHAR: return "CHAR";
        case TokenType::KW_BOOLEAN: return "BOOLEAN";
        case TokenType::KW_VOID: return "VOID";
        case TokenType::KW_IF: return "IF";
        case TokenType::KW_ELSE: return "ELSE";
        case TokenType::KW_FOR: return "FOR";
        case TokenType::KW_WHILE: return "WHILE";
        case TokenType::KW_SCANF: return "SCANF";
        case TokenType::KW_PRINTLN: return "PRINTLN";
        case TokenType::KW_MAIN: return "MAIN";
        case TokenType::KW_RETURN: return "RETURN";
        case TokenType::KW_FUNC: return "FUNC";
        case TokenType::ASSIGN: return "=";
        case TokenType::PLUS: return "+";
        case TokenType::MINUS: return "-";
        case TokenType::MULT: return "*";
        case TokenType::DIV: return "/";
        case TokenType::MOD: return "%";
        case TokenType::AND: return "&&";
        case TokenType::OR: return "||";
        case TokenType::NOT: return "!";
        case TokenType::COMP: return "COMP";
        case TokenType::LPAREN: return "(";
        case TokenType::RPAREN: return ")";
        case TokenType::LBRACKET: return "[";
        case TokenType::RBRACKET: return "]";
        case TokenType::LBRACE: return "{";
        case TokenType::RBRACE: return "}";
        case TokenType::COMMA: return ",";
        case TokenType::SEMICOLON: return ";";
        case TokenType::UNKNOWN: return "UNKNOWN";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
        default: return "UNKNOWN";
    }
}

struct Token {
    TokenType type = TokenType::END_OF_FILE;
    std::string lexeme;
    int attribute = -1;
    int line = 1;
    int col = 1;

    std::string toString() const {
        if (type == TokenType::ID) {
            return "<ID," + std::to_string(attribute) + ">";
        }
        return "<" + tokenTypeToString(type) + ">";
    }

    std::string to_json() const {
        std::ostringstream oss;
        std::string attr_json = (attribute != -1) ? std::to_string(attribute) : "null";
        oss << "{\"type\":\"" << escape_json(tokenTypeToString(type))
            << "\",\"lexeme\":\"" << escape_json(lexeme)
            << "\",\"attr\":" << attr_json
            << ",\"line\":" << line
            << ",\"col\":" << col << "}";
        return oss.str();
    }

private:
    static std::string escape_json(const std::string& s) {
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
};

struct LexerError {
    int line;
    int col;
    std::string lexeme;
    std::string message;

    std::string to_json() const {
        std::ostringstream oss;
        oss << "{\"line\":" << line
            << ",\"col\":" << col
            << ",\"lexeme\":\"" << escape_json(lexeme)
            << "\",\"message\":\"" << escape_json(message) << "\"}";
        return oss.str();
    }

private:
    static std::string escape_json(const std::string& s) {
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
};

struct LexerOutput {
    std::vector<Token> tokens;
    std::vector<LexerError> errors;
    std::string symbols_json;

    std::string to_json() const {
        std::ostringstream oss;
        oss << "{\"tokens\":[";
        for (size_t i = 0; i < tokens.size(); ++i) {
            if (i > 0) oss << ",";
            oss << tokens[i].to_json();
        }
        oss << "],\"errors\":[";
        for (size_t i = 0; i < errors.size(); ++i) {
            if (i > 0) oss << ",";
            oss << errors[i].to_json();
        }
        oss << "],\"symbols\":" << (symbols_json.empty() ? "[]" : symbols_json) << "}";
        return oss.str();
    }
};

#endif // TOKEN_H
