#include <iostream>
#include <cctype>
#include <string>

using namespace std;

// Token types
enum class LexemeType {
    IDENTIFIER,     // 11
    INTEGER,        // 10
    ADD_OPERATOR,   // 21
    SUB_OPERATOR,
    MUL_OPERATOR,
    DIV_OPERATOR,   // 24
    ASSIGN_OPERATOR,
    LEFT_PARENTHESIS,     // 25
    RIGHT_PARENTHESIS,    // 26
    LEFT_BRACE,
    RIGHT_BRACE,
    LEFT_BRACKET,
    RIGHT_BRACKET,
    SEMICOLON,
    KEYWORD_IF,
    KEYWORD_FOR,
    KEYWORD_WHILE,
    LESS_THAN_OPERATOR,
    GREATER_THAN_OPERATOR,
    LESS_EQUAL_OPERATOR,
    GREATER_EQUAL_OPERATOR,
    END_OF_INPUT,    // -1
    INVALID_TOKEN
};

struct Lexeme {
    LexemeType type;
    string value;
};

// Convert LexemeType to string
string lexemeTypeToString(LexemeType type) {
    switch (type) {
    case LexemeType::IDENTIFIER: return "IDENTIFIER";
    case LexemeType::INTEGER: return "INTEGER";
    case LexemeType::ADD_OPERATOR: return "ADD_OPERATOR";
    case LexemeType::SUB_OPERATOR: return "SUB_OPERATOR";
    case LexemeType::MUL_OPERATOR: return "MUL_OPERATOR";
    case LexemeType::DIV_OPERATOR: return "DIV_OPERATOR";
    case LexemeType::ASSIGN_OPERATOR: return "ASSIGN_OPERATOR";
    case LexemeType::LEFT_PARENTHESIS: return "LEFT_PARENTHESIS";
    case LexemeType::RIGHT_PARENTHESIS: return "RIGHT_PARENTHESIS";
    case LexemeType::LEFT_BRACE: return "LEFT_BRACE";
    case LexemeType::RIGHT_BRACE: return "RIGHT_BRACE";
    case LexemeType::LEFT_BRACKET: return "LEFT_BRACKET";
    case LexemeType::RIGHT_BRACKET: return "RIGHT_BRACKET";
    case LexemeType::SEMICOLON: return "SEMICOLON";
    case LexemeType::KEYWORD_IF: return "KEYWORD_IF";
    case LexemeType::KEYWORD_FOR: return "KEYWORD_FOR";
    case LexemeType::KEYWORD_WHILE: return "KEYWORD_WHILE";
    case LexemeType::LESS_THAN_OPERATOR: return "LESS_THAN_OPERATOR";
    case LexemeType::GREATER_THAN_OPERATOR: return "GREATER_THAN_OPERATOR";
    case LexemeType::LESS_EQUAL_OPERATOR: return "LESS_EQUAL_OPERATOR";
    case LexemeType::GREATER_EQUAL_OPERATOR: return "GREATER_EQUAL_OPERATOR";
    case LexemeType::END_OF_INPUT: return "END_OF_INPUT";
    case LexemeType::INVALID_TOKEN: return "INVALID_TOKEN";
    default: return "UNKNOWN";
    }
}

Lexeme getNextLexeme() {
    char c;

    // Skip whitespace
    while (cin.get(c) && isspace(c));

    if (cin.eof()) return { LexemeType::END_OF_INPUT, "EOF" };

    switch (c) {
    case '+': return { LexemeType::ADD_OPERATOR, "+" };
    case '-': return { LexemeType::SUB_OPERATOR, "-" };
    case '*': return { LexemeType::MUL_OPERATOR, "*" };
    case '/': return { LexemeType::DIV_OPERATOR, "/" };
    case '=': return { LexemeType::ASSIGN_OPERATOR, "=" };
    case '(': return { LexemeType::LEFT_PARENTHESIS, "(" };
    case ')': return { LexemeType::RIGHT_PARENTHESIS, ")" };
    case '{': return { LexemeType::LEFT_BRACE, "{" };
    case '}': return { LexemeType::RIGHT_BRACE, "}" };
    case '[': return { LexemeType::LEFT_BRACKET, "[" };
    case ']': return { LexemeType::RIGHT_BRACKET, "]" };
    case ';': return { LexemeType::SEMICOLON, ";" };
    case '<': {
        if (cin.peek() == '=') {
            cin.get();
            return { LexemeType::LESS_EQUAL_OPERATOR, "<=" };
        }
        return { LexemeType::LESS_THAN_OPERATOR, "<" };
    }
    case '>': {
        if (cin.peek() == '=') {
            cin.get();
            return { LexemeType::GREATER_EQUAL_OPERATOR, ">=" };
        }
        return { LexemeType::GREATER_THAN_OPERATOR, ">" };
    }
    }

    if (isdigit(c)) {
        string number(1, c);
        while (cin.get(c) && isdigit(c)) number += c;
        cin.unget();
        return { LexemeType::INTEGER, number };
    }

    if (isalpha(c)) {
        string identifier(1, c);
        while (cin.get(c) && isalnum(c)) identifier += c;
        cin.unget();

        if (identifier == "if") return { LexemeType::KEYWORD_IF, identifier };
        if (identifier == "for") return { LexemeType::KEYWORD_FOR, identifier };
        if (identifier == "while") return { LexemeType::KEYWORD_WHILE, identifier };

        return { LexemeType::IDENTIFIER, identifier };
    }

    return { LexemeType::INVALID_TOKEN, string(1, c) };
}

int main() {
    cout << "Enter input (Ctrl+D on Unix/Linux, Ctrl+Z then Enter on Windows to end):" << endl;

    while (true) {
        Lexeme lex = getNextLexeme();
        cout << "Next lexeme is: " << lexemeTypeToString(lex.type) << " Lexeme value: " << lex.value << endl;
        if (lex.type == LexemeType::END_OF_INPUT) break;
        if (lex.type == LexemeType::INVALID_TOKEN) {
            cerr << "Error: Invalid lexeme '" << lex.value << "'" << endl;
        }
    }

    return 0;
}
