<<<<<<< HEAD
#include "lexer.h"

=======
#include "Lexer.h"
#include "Parser.h"
#include "SemanticAnalyzer.h"
#include "SymbolTable.h"
<<<<<<< HEAD
>>>>>>> main
#include <gtk/gtk.h>
#include <webkit2/webkit2.h>

=======

#include <gtk/gtk.h>
#include <webkit2/webkit2.h>

#include <filesystem>
>>>>>>> main
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
<<<<<<< HEAD
#include <iostream>
<<<<<<< HEAD
#include <algorithm>

// Equivalente a main.rs — punto de entrada con WebView usando GTK + WebKit2GTK

// ─── Utilidades ──────────────────────────────────────────────────────────

/// Lee el contenido completo de un archivo de texto.
=======

>>>>>>> main
static std::string read_file(const std::string& path) {
    std::ifstream file(path);
=======
#include <utility>

static bool read_file(const std::string& path, std::string& content) {
    std::ifstream file(path, std::ios::binary);
>>>>>>> main
    if (!file.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo: " << path << std::endl;
        return false;
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    content = ss.str();
    return true;
}

<<<<<<< HEAD
/// Escapa una cadena para poder insertarla dentro de comillas simples en JS.
=======
>>>>>>> main
static std::string escape_for_js(const std::string& s) {
    std::string result;
    result.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '\\': result += "\\\\"; break;
            case '\'': result += "\\'";  break;
            case '\n': result += "\\n";  break;
            case '\r': result += "\\r";  break;
            default:   result += c;      break;
        }
    }
    return result;
}

<<<<<<< HEAD
<<<<<<< HEAD
// ─── Callback IPC: recibe el código fuente del JS y responde con JSON ────

static void on_script_message(WebKitUserContentManager* manager,
                               WebKitJavascriptResult* js_result,
                               gpointer user_data) {
    (void)manager;
    (void)user_data;

    JSCValue* value = webkit_javascript_result_get_js_value(js_result);
    if (!jsc_value_is_string(value)) return;

    gchar* source_code_raw = jsc_value_to_string(value);
    std::string source_code(source_code_raw);
    g_free(source_code_raw);

    // Ejecutar el análisis léxico
    LexerOutput output = Lexer::analyze(source_code);

    // Convertir resultado a JSON
    std::string json = output.to_json();

    // Enviar resultado de vuelta a JavaScript
    std::string script = "showResults('" + escape_for_js(json) + "')";

    WebKitWebView* webview = WEBKIT_WEB_VIEW(user_data);
    webkit_web_view_evaluate_javascript(webview, script.c_str(), -1,
                                        nullptr, nullptr, nullptr, nullptr);
}

// ─── Main ────────────────────────────────────────────────────────────────

int main(int argc, char* argv[]) {
    gtk_init(&argc, &argv);

    // Crear ventana principal
    GtkWidget* window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "LexLP - Fase 1: Lectura + Números");
    gtk_window_set_default_size(GTK_WINDOW(window), 1000, 700);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), nullptr);

    // Configurar el content manager para recibir mensajes desde JS
    WebKitUserContentManager* content_manager = webkit_user_content_manager_new();
    webkit_user_content_manager_register_script_message_handler(content_manager, "ipc");

    // Crear el WebView
    GtkWidget* webview = webkit_web_view_new_with_user_content_manager(content_manager);

    // Conectar el handler de mensajes IPC (pasamos el webview como user_data)
    g_signal_connect(content_manager, "script-message-received::ipc",
                     G_CALLBACK(on_script_message), webview);

    // Cargar el HTML desde el archivo ui/index.html
    std::string html_content = read_file("ui/index.html");
    if (!html_content.empty()) {
        webkit_web_view_load_html(WEBKIT_WEB_VIEW(webview), html_content.c_str(), nullptr);
    }

    // Agregar el webview a la ventana
    gtk_container_add(GTK_CONTAINER(window), webview);

=======
static void execute_analysis_and_export(const std::string& source_code, std::string& json_output) {
=======
struct AnalysisResult {
    LexerOutput lexer;
    ParseResult parser;
    SemanticResult semantic;
    bool outputs_ok = true;
};

static AnalysisResult execute_analysis_and_export(const std::string& source_code,
                                                  std::string& json_output) {
>>>>>>> main
    SymbolTable symTable;
    LexerOutput output = Lexer::analyze(source_code, symTable);

    ParseResult parseResult;
    if (output.errors.empty()) {
        parseResult = Parser::parse(output.tokens);
    } else {
        // Evita errores sintácticos en cascada cuando el flujo léxico ya falló.
        parseResult.executed = false;
        parseResult.accepted = false;
    }

    SemanticResult semanticResult;
    if (output.errors.empty() && parseResult.accepted && parseResult.ast) {
        SemanticAnalyzer semanticAnalyzer;
        semanticResult = semanticAnalyzer.analyze(parseResult.ast);
    } else {
        semanticResult.executed = false;
        semanticResult.valid = false;
    }

    bool outputs_ok = true;
    std::error_code ec;
    std::filesystem::create_directories("output", ec);
    if (ec) {
        std::cerr << "Error: No se pudo crear el directorio output/: "
                  << ec.message() << std::endl;
        outputs_ok = false;
    }

    // Archivo de Tokens (Formato exigido por la entrega)
    std::ofstream out_tokens("output/tokens.txt");
    if (!out_tokens.is_open()) {
        std::cerr << "Error: No se pudo escribir output/tokens.txt" << std::endl;
        outputs_ok = false;
    } else {
        bool firstToken = true;
        for (const auto& t : output.tokens) {
            if (!firstToken) {
                out_tokens << " ";
            }
            out_tokens << t.toString();
            firstToken = false;
        }
        out_tokens << "\n";
        if (!out_tokens.good()) {
            std::cerr << "Error al escribir output/tokens.txt" << std::endl;
            outputs_ok = false;
        }
    }

    // Tabla de Símbolos: 6 campos semánticos si se ejecutó la fase semántica,
    // o tabla léxica como respaldo si falló el análisis léxico/sintáctico.
    bool sym_ok = semanticResult.executed
                      ? semanticResult.symbolTable.exportSemanticToFile(
                            "output/tabla_simbolos.txt")
                      : symTable.exportToFile("output/tabla_simbolos.txt");
    if (!sym_ok) {
        std::cerr << "Error: No se pudo escribir output/tabla_simbolos.txt"
                  << std::endl;
        outputs_ok = false;
    }

    // Errores léxicos
    std::ofstream out_errors("output/errores.txt");
    if (!out_errors.is_open()) {
        std::cerr << "Error: No se pudo escribir output/errores.txt" << std::endl;
        outputs_ok = false;
    } else {
        out_errors << "Línea\tColumna\tLexema\tResultado\n";
        for (const auto& e : output.errors) {
            out_errors << e.line << "\t" << e.col << "\t" << e.lexeme
                       << "\tERROR_LEXICO\n";
        }
        if (!out_errors.good()) {
            std::cerr << "Error al escribir output/errores.txt" << std::endl;
            outputs_ok = false;
        }
    }

    // Errores sintácticos
    std::ofstream out_syntax("output/errores_sintacticos.txt");
    if (!out_syntax.is_open()) {
        std::cerr << "Error: No se pudo escribir output/errores_sintacticos.txt"
                  << std::endl;
        outputs_ok = false;
    } else {
        out_syntax << "Línea\tColumna\tEncontrado\tEsperado\tMensaje\n";
        for (const auto& e : parseResult.errors) {
            out_syntax << e.line << "\t" << e.col << "\t" << e.found << "\t"
                       << e.expected << "\t" << e.message << "\n";
        }
        if (!out_syntax.good()) {
            std::cerr << "Error al escribir output/errores_sintacticos.txt"
                      << std::endl;
            outputs_ok = false;
        }
    }

    // Resultado global del análisis sintáctico
    std::ofstream out_result("output/resultado_sintactico.txt");
    if (!out_result.is_open()) {
        std::cerr << "Error: No se pudo escribir output/resultado_sintactico.txt"
                  << std::endl;
        outputs_ok = false;
    } else {
        if (!parseResult.executed) {
            out_result << "NO EJECUTADO\n";
        } else if (parseResult.accepted) {
            out_result << "ACEPTADO\n";
        } else {
            out_result << "RECHAZADO\n";
        }
        if (!out_result.good()) {
            std::cerr << "Error al escribir output/resultado_sintactico.txt"
                      << std::endl;
            outputs_ok = false;
        }
    }

    // Árbol de sintaxis abstracta en texto.
    std::ofstream out_ast_txt("output/ast.txt");
    if (!out_ast_txt.is_open()) {
        std::cerr << "Error: No se pudo escribir output/ast.txt" << std::endl;
        outputs_ok = false;
    } else {
        if (parseResult.ast) {
            out_ast_txt << parseResult.ast->to_text();
        } else {
            out_ast_txt << "AST no generado: hay errores lexicos o sintacticos.\n";
        }
        if (!out_ast_txt.good()) {
            std::cerr << "Error al escribir output/ast.txt" << std::endl;
            outputs_ok = false;
        }
    }

    // Árbol de sintaxis abstracta en JSON.
    std::ofstream out_ast_json("output/ast.json");
    if (!out_ast_json.is_open()) {
        std::cerr << "Error: No se pudo escribir output/ast.json" << std::endl;
        outputs_ok = false;
    } else {
        if (parseResult.ast) {
            out_ast_json << parseResult.ast->to_json();
        } else {
            out_ast_json << "null";
        }
        out_ast_json << "\n";
        if (!out_ast_json.good()) {
            std::cerr << "Error al escribir output/ast.json" << std::endl;
            outputs_ok = false;
        }
    }

    // Errores semánticos
    std::ofstream out_sem_errors("output/errores_semanticos.txt");
    if (!out_sem_errors.is_open()) {
        std::cerr << "Error: No se pudo escribir output/errores_semanticos.txt"
                  << std::endl;
        outputs_ok = false;
    } else {
        out_sem_errors << "Línea\tTipo\tSímbolo\tDescripción\n";
        for (const auto& e : semanticResult.errors) {
            out_sem_errors << e.line << "\t" << e.errorType << "\t" << e.symbol
                           << "\t" << e.message << "\n";
        }
        if (!out_sem_errors.good()) {
            std::cerr << "Error al escribir output/errores_semanticos.txt"
                      << std::endl;
            outputs_ok = false;
        }
    }

    // Resultado global del análisis semántico
    std::ofstream out_sem_result("output/resultado_semantico.txt");
    if (!out_sem_result.is_open()) {
        std::cerr << "Error: No se pudo escribir output/resultado_semantico.txt"
                  << std::endl;
        outputs_ok = false;
    } else {
        out_sem_result << semanticResult.statusText() << "\n";
        if (!out_sem_result.good()) {
            std::cerr << "Error al escribir output/resultado_semantico.txt"
                      << std::endl;
            outputs_ok = false;
        }
    }

    json_output = output.to_json();
    if (!json_output.empty() && json_output.back() == '}') {
        json_output.pop_back();
        json_output += ",\"syntax\":" + parseResult.to_json();
        json_output += ",\"ast\":";
        json_output += parseResult.ast ? parseResult.ast->to_json() : "null";
        json_output += ",\"semantic\":" + semanticResult.to_json();
        json_output +=
            ",\"semanticSymbols\":" + semanticResult.symbolTable.to_semantic_json();
        json_output += "}";
    }

    return AnalysisResult{std::move(output), std::move(parseResult),
                          std::move(semanticResult), outputs_ok};
}

static void print_lexical_errors(const std::vector<LexerError>& errors) {
    for (const auto& e : errors) {
        std::cerr << "Línea " << e.line << ", columna " << e.col
                  << " (léxico): " << e.message << " ['" << e.lexeme << "']\n";
    }
}

static void print_syntax_errors(const std::vector<SyntaxError>& errors) {
    for (const auto& e : errors) {
        std::cerr << "Línea " << e.line << ", columna " << e.col
                  << " (sintáctico): " << e.message << "\n";
    }
}

static void print_semantic_errors(const std::vector<SemanticError>& errors) {
    for (const auto& e : errors) {
        std::cerr << e.to_line() << "\n";
    }
}

static int run_cli(const std::string& path) {
    std::string source_code;
    if (!read_file(path, source_code)) {
        return 1;
    }

    std::string json;
    AnalysisResult result = execute_analysis_and_export(source_code, json);

    if (!result.lexer.errors.empty()) {
        print_lexical_errors(result.lexer.errors);
        std::cerr << "Análisis sintáctico no ejecutado: corrige los errores "
                     "léxicos primero."
                  << std::endl;
        return 1;
    }

    if (!result.parser.executed) {
        std::cerr << "Análisis sintáctico no ejecutado." << std::endl;
        return 1;
    }

    if (!result.parser.accepted) {
        print_syntax_errors(result.parser.errors);
        std::cout << "Resultado sintáctico: RECHAZADO" << std::endl;
    } else {
        std::cout << "Resultado sintáctico: ACEPTADO" << std::endl;
        if (result.parser.ast) {
            std::cout << "AST guardado en output/ast.txt y output/ast.json"
                      << std::endl;
        }
        if (result.semantic.executed) {
            if (!result.semantic.valid) {
                print_semantic_errors(result.semantic.errors);
            }
            std::cout << "Resultado semántico: "
                      << result.semantic.statusText() << std::endl;
        }
    }

    if (result.outputs_ok) {
        std::cout << "Resultados guardados en la carpeta output/" << std::endl;
    } else {
        std::cerr << "No se pudieron guardar todos los resultados en output/"
                  << std::endl;
    }

    return (result.parser.accepted && result.semantic.valid && result.outputs_ok)
               ? 0
               : 1;
}

static void on_script_message(WebKitUserContentManager* manager,
                               WebKitJavascriptResult* js_result,
                               gpointer user_data) {
    (void)manager;

    JSCValue* value = webkit_javascript_result_get_js_value(js_result);
    if (!jsc_value_is_string(value)) return;

    gchar* source_code_raw = jsc_value_to_string(value);
    std::string source_code(source_code_raw);
    g_free(source_code_raw);

    std::string json;
    execute_analysis_and_export(source_code, json);

    std::string script = "showResults('" + escape_for_js(json) + "')";

    WebKitWebView* webview = WEBKIT_WEB_VIEW(user_data);
    webkit_web_view_evaluate_javascript(webview, script.c_str(), -1,
                                        nullptr, nullptr, nullptr, nullptr,
                                        nullptr);
}

static void print_usage(const char* program) {
    std::cout << "Uso:\n"
              << "  " << program << "                 # Abre la interfaz gráfica\n"
              << "  " << program << " archivo.lp        # Analiza en modo CLI\n"
              << "  " << program << " --help            # Muestra esta ayuda\n";
}

int main(int argc, char* argv[]) {
    if (argc == 2) {
        std::string arg = argv[1];
        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        }
        return run_cli(arg);
    }

    if (argc > 2) {
        std::cerr << "Error: demasiados argumentos." << std::endl;
        print_usage(argv[0]);
        return 2;
    }

    // Modo GUI Normal
    gtk_init(&argc, &argv);

    GtkWidget* window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "LexLP Studio");
    gtk_window_set_default_size(GTK_WINDOW(window), 1000, 700);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), nullptr);

    WebKitUserContentManager* content_manager = webkit_user_content_manager_new();
    webkit_user_content_manager_register_script_message_handler(content_manager,
                                                                "ipc");

    GtkWidget* webview =
        webkit_web_view_new_with_user_content_manager(content_manager);

    g_signal_connect(content_manager, "script-message-received::ipc",
                     G_CALLBACK(on_script_message), webview);

<<<<<<< HEAD
    std::string html_content = read_file("lexer_ui.html");
    std::string base_uri = "";
    if (!html_content.empty()) {
        gchar* current_dir = g_get_current_dir();
        base_uri = "file://" + std::string(current_dir) + "/";
        g_free(current_dir);
    } else {
        html_content = read_file("ui/index.html");
        if (!html_content.empty()) {
            gchar* current_dir = g_get_current_dir();
            base_uri = "file://" + std::string(current_dir) + "/ui/";
            g_free(current_dir);
        }
    }

    if (!html_content.empty()) {
        webkit_web_view_load_html(WEBKIT_WEB_VIEW(webview), html_content.c_str(), base_uri.c_str());
    }

    gtk_container_add(GTK_CONTAINER(window), webview);
>>>>>>> main
=======
    std::string html_content;
    if (read_file("ui/index.html", html_content)) {
        gchar* current_dir = g_get_current_dir();
        std::string base_uri =
            "file://" + std::string(current_dir) + "/ui/";
        g_free(current_dir);

        webkit_web_view_load_html(WEBKIT_WEB_VIEW(webview),
                                  html_content.c_str(), base_uri.c_str());
        gtk_container_add(GTK_CONTAINER(window), webview);
    } else {
        GtkWidget* label = gtk_label_new(
            "No se encontró ui/index.html.\n"
            "Ejecuta el programa desde la raíz del repositorio.");
        gtk_container_add(GTK_CONTAINER(window), label);
    }

>>>>>>> main
    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
