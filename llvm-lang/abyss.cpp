#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

/**
 * TODO
 * - Handle pair tokens better
 * - Handle print
 */

// clang-format off
#define ABYSS_IS_SPACE(param1) ((std::isspace(static_cast<unsigned char>(param1)) == true) || (param1 == ' ') || (param1 == '\n') || (param1 == '\r') || (param1 == '\t'))

class AbyssCompiler
{
private:
  enum class TokenType
  {
    TOKEN_EOF                                 = 256,
    TOKEN_MAIN,
    TOKEN_FN,
    TOKEN_EXTERN,
    TOKEN_PRINT,
    TOKEN_RETURN                              = 251,

    TOKEN_IDENTIFIER                          = 199,
    TOKEN_NUMBER                              = 198,

    TOKEN_OPEN_ROUND_BRACKET                  = 197,
    TOKEN_CLOSE_ROUND_BRACKET                 = 196,
    TOKEN_OPEN_CURLY_BRACKET                  = 195,
    TOKEN_CLOSE_CURLY_BRACKET                 = 194,
    TOKEN_OPEN_SQUARE_BRACKET                 = 193,
    TOKEN_CLOSE_SQUARE_BRACKET                = 192,
    TOKEN_DOUBLE_QUOTATION_MARK_PAIR          = 192,
    TOKEN_SEMICOLON                           = 191,
    TOKEN_COLON                               = 190,
    TOKEN_ARROW                               = 189,
    TOKEN_MINUS                               = 188,
    TOKEN_PLUS                                = 187,
    TOKEN_DECREMENT                           = 186,
    TOKEN_INCREMENT                           = 185,
  };

public:
  struct Token
  {
    TokenType type{};
    std::string value{};
  };

public:
  [[nodiscard]] auto initialize(std::filesystem::path &file_path) -> bool;
  [[nodiscard]] auto get_next_token() -> Token;
  [[nodiscard]] auto get_token_count() -> uint16_t;

  [[nodiscard]] auto get_all_tokens() -> std::vector<Token>;

  [[nodiscard]] auto generate_assembly() -> bool;

private:
  auto collect_all_token() -> void;
  auto forward_and_consume_token(std::string &current_code_text, char &front_char) -> void;
  auto skip_whitespace_and_comments() -> void;

private:
  std::vector<Token> m_all_tokens{};

  std::string m_source_code_text{};
  double m_number_value{};
};
// clang-format on

/// ####--------------------------------------------------------------------- //

int main()
{
  printf("Abyss Compiler\n");
  printf("###---------------------+++\n\n");

  std::filesystem::path source_code_file = "main.abyss";

  /// Abyss Compiler Start
  AbyssCompiler abyss_compiler{};
  auto is_compiler_ready = abyss_compiler.initialize(source_code_file);
  if (is_compiler_ready == false)
  {
    return EXIT_FAILURE;
  }

  printf("\033[0;34m[DEBUG] Token count: %d\n\033[0m",
         abyss_compiler.get_token_count());

  // auto tk1 = abyss_compiler.get_next_token();
  // printf("\033[0;32m[INFO] Token => %d = %s\n++++++++++\n\033[0m",
  //        static_cast<int>(tk1.type), tk1.value.c_str());

  auto o = abyss_compiler.get_all_tokens();
  for (auto &l : o)
  {
    printf("%d = %s\n", static_cast<int>(l.type), l.value.c_str());
  }

  printf("\033[0;32m[INFO] Generating assembly code...\n\033[0m");
  auto is_assembly_generated = abyss_compiler.generate_assembly();
  if (is_assembly_generated == false)
  {
    printf("\033[1;91m[ERROR] Failed to generate assembly code\n\033[0m");
    return EXIT_FAILURE;
  }

  printf("###---------------------+++\n\n");
  return EXIT_SUCCESS;
}

/// ####--------------------------------------------------------------------- //

auto AbyssCompiler::initialize(std::filesystem::path &file_path) -> bool
{
  bool is_success = false;

  /// Check file extension
  if (file_path.extension() == "abyss")
  {
    printf("\033[1;91m[ERROR] Failed to open the source code: \"%s\"\n\033[0m",
           file_path.relative_path().string().c_str());
    return EXIT_FAILURE;
  }

  std::ostringstream sc_text{};
  std::ifstream sc_file(file_path.string());

  /// Open file
  sc_text << sc_file.rdbuf();
  sc_file.close();
  if (sc_text.str().empty() == true)
  {
    printf("\033[1;91m[ERROR] Invalid source code to be parsed\n\033[0m");
    return is_success;
  }

  m_source_code_text = sc_text.str();
  is_success = true;

  collect_all_token();

  return is_success;
}

auto AbyssCompiler::get_next_token() -> Token
{
  bool is_number = false;

  /// Skip process whitespace, newline, and comments
  skip_whitespace_and_comments();

  if (m_source_code_text.empty() == true || m_source_code_text.size() == 1 ||
      m_source_code_text.front() == EOF || m_source_code_text.front() == '\0')
  {
    return {TokenType::TOKEN_EOF, "\n\t"};
  }

  char front_char = m_source_code_text.front();
  m_source_code_text.erase(0, 1);
  // printf("\033[0;34m[DEBUG] Parsed char => [[%c]]\n\033[0m", front_char);
  // printf("\033[0;34m[DEBUG] Parsed text => {{%s}}\n\033[0m",
  // m_source_code_text.c_str());

  std::string current_code_text{};
  auto current_code_char = front_char;

  while (ABYSS_IS_SPACE(front_char) == false)
  {
    /// Non alphabets & numbers
    if (std::isalnum(front_char) == false)
    {
      switch (front_char)
      {
      case '(':
        return {TokenType::TOKEN_OPEN_ROUND_BRACKET, "("};
      case ')':
        return {TokenType::TOKEN_CLOSE_ROUND_BRACKET, ")"};
      case '{':
        return {TokenType::TOKEN_OPEN_CURLY_BRACKET, "{"};
      case '}':
        return {TokenType::TOKEN_CLOSE_CURLY_BRACKET, "}"};
      case ':':
        return {TokenType::TOKEN_COLON, ":"};
      case '+':
        return {TokenType::TOKEN_PLUS, "+"};
      }

      /// Concatenated tokens
      if (front_char == '-')
      {
        switch (m_source_code_text.empty() ? '\0' : m_source_code_text.front())
        {
        case '>':
        {
          forward_and_consume_token(current_code_text, front_char);
          return {TokenType::TOKEN_ARROW, "->"};
        }
        case '-':
        {
          forward_and_consume_token(current_code_text, front_char);
          return {TokenType::TOKEN_DECREMENT, "--"};
        }
        }
        return {TokenType::TOKEN_MINUS, "-"};
      }

      /// Text string inside a pair of double quotation mark
      // if (front_char == '"')
      // {
      //   while(std::isalnum(front_char) == true)
      //   {
      //   }
      // }
    }

    /// Digits/numbers
    while (std::isdigit(static_cast<unsigned char>(front_char)))
    {
      is_number = true;
      forward_and_consume_token(current_code_text, front_char);
    }

    if (is_number == true)
    {
      is_number = false;
      m_number_value = std::stod(current_code_text);
      return {TokenType::TOKEN_NUMBER, std::to_string(m_number_value)};
    }

    /// Grab all string until space/non alphabets
    while (std::isalpha(static_cast<unsigned char>(front_char)))
    {
      forward_and_consume_token(current_code_text, front_char);
    }

    if (current_code_text == "fn")
    {
      return {TokenType::TOKEN_FN, "fn"};
    }
    else if (current_code_text == "extern")
    {
      return {TokenType::TOKEN_EXTERN, "extern"};
    }
    else if (current_code_text == "main")
    {
      return {TokenType::TOKEN_MAIN, "main"};
    }
    else if (current_code_text == "print")
    {
      return {TokenType::TOKEN_PRINT, "print"};
    }
    else if (current_code_text == "return")
    {
      return {TokenType::TOKEN_RETURN, "return"};
    }

    return {TokenType::TOKEN_IDENTIFIER, std::string{current_code_char}};
  }

  return {TokenType::TOKEN_IDENTIFIER, std::string{current_code_char}};
}

auto AbyssCompiler::get_token_count() -> uint16_t
{
  return m_all_tokens.size();
}

auto AbyssCompiler::get_all_tokens() -> std::vector<Token>
{
  return m_all_tokens;
}

auto AbyssCompiler::generate_assembly() -> bool
{
  bool is_success = false;

  std::stringstream assembly_code{};
  assembly_code << "default rel\n";
  assembly_code << "global main\n\n";
  assembly_code << "section .text\n";
  assembly_code << "main:\n";
  assembly_code << "\tmov eax, " << m_number_value << "\n";
  assembly_code << "\tret\n";

  std::ofstream assembly_file("code.asm");
  if (assembly_file.is_open())
  {
    assembly_file << assembly_code.str();
    assembly_file.close();
  }
  else
  {
    return is_success;
  }

  int exit_code = std::system("nasm -f win64 code.asm -o code.obj");
  if (exit_code == 0)
  {
    printf("\033[0;32m[INFO] Assembly code generated successfully!\n\033[0m");
    is_success = true;
  }

  return is_success;
}

/// ####--------------------------------------------------------------------- //
auto AbyssCompiler::collect_all_token() -> void
{
  auto temp_code = m_source_code_text;
  // printf("\033[0;32m[INFO] Source Code -> \"%s\"\n\033[0m",
  // temp_code.c_str());

  while (true)
  {
    auto token = get_next_token();
    if (token.type == TokenType::TOKEN_EOF || token.value.c_str() == '\0')
    {
      break;
    }
    m_all_tokens.push_back(token);
  }

  m_source_code_text = temp_code;
}

auto AbyssCompiler::forward_and_consume_token(std::string &current_code_text,
                                              char &front_char) -> void
{
  // WARNING: Operator overloading is shuka bylyat
  current_code_text += front_char;

  if (m_source_code_text.empty())
  {
    front_char = '\0';
    return;
  }

  front_char = m_source_code_text.front();
  m_source_code_text.erase(0, 1);

  switch (front_char)
  {
  case '>':
  case '"':
  case '#':
    m_source_code_text.erase(0, 1);
  }
}

auto AbyssCompiler::skip_whitespace_and_comments() -> void
{
  while (!m_source_code_text.empty())
  {
    char c = m_source_code_text.front();

    if (ABYSS_IS_SPACE(c) == true)
    {
      m_source_code_text.erase(0, 1);
    }
    else if (c == '#')
    {
      auto eol = m_source_code_text.find('\n');
      m_source_code_text.erase(0, eol == std::string::npos ? eol : eol);
    }
    else
    {
      break;
    }
  }
}
