use std::io;
use std::sync::atomic::{AtomicBool, Ordering};

static IS_ERROR: AtomicBool = AtomicBool::new(false);

#[allow(dead_code)]
#[derive(Debug)]
enum TokenType {
    Identifier = 0,
    Number,
    LeftParen,
    RightParen,
    LeftBrace,
    RightBrace,
    Return,
    Fn,
    Main,
    Eof,
}

#[allow(dead_code)]
#[derive(Debug)]
struct Token {
    token_type: TokenType,
    lexeme: String,
    line: i32,
    // TODO: literal number
}

impl Token {
    fn new(token_type: TokenType, lexeme: String, line: i32) -> Self {
        Self {
            token_type,
            lexeme,
            line,
        }
    }

    fn to_string(&self) -> String {
        format!(
            "\x1b[0;32m[INFO] Token: {:?}, Lexeme: {}, Line: {}\x1b[0m",
            self.token_type, self.lexeme, self.line
        )
    }
}

/// ----------------------------------------------------------------#
/// ----------------------------------------------------------------#

#[allow(dead_code)]
#[derive(Debug)]
struct Scanner {
    source_code: String,
    tokens: Vec<Token>,
    start: i32,
    current: i32,
    line: i32,
}

impl Scanner {
    fn new(source_code: String) -> Self {
        Self {
            source_code,
            tokens: Vec::new(),
            start: 0,
            current: 0,
            line: 1,
        }
    }

    fn is_at_end(&mut self) -> bool {
        return self.current >= self.source_code.len() as i32;
    }

    fn advance(&mut self) -> char {
        return self
            .source_code
            .chars()
            .nth({
                let tmp = self.current;
                self.current += 1;
                tmp as usize
            })
            .expect("[ERROR] Failed to get a character from the source code");
    }

    fn add_token(&mut self, token_type: TokenType) {
        let text: String = self
            .source_code
            .chars()
            .skip(self.start as usize)
            .take(self.current as usize)
            .collect();
        self.tokens.push(Token {
            token_type: token_type,
            lexeme: text,
            line: self.line,
        });
    }

    fn scan_token(&mut self) {
        let c: char = self.advance();
        match c {
            '(' => self.add_token(TokenType::LeftParen),
            _ => message_error(self.line, "Invalid character to be scanned!"),
        }
    }
}

/// ----------------------------------------------------------------#
/// ----------------------------------------------------------------#

fn main() {
    println!("\x1b[0;35mCrafting Interpreter\x1b[0m");

    let mut args = String::new();
    io::stdin()
        .read_line(&mut args)
        .expect("[ERROR] Failed to read arguments");

    let arg: Vec<&str> = args.split_whitespace().collect();
    println!("");

    if arg.len() > 1 {
        println!("crafing-interpreter.exe <script.abyss>");
        std::process::exit(64);
    } else if arg.len() == 1 {
        let _result = run_file(arg.get(0).unwrap());
    } else {
        run_prompt();
    }
}

/// ----------------------------------------------------------------#
/// ----------------------------------------------------------------#

fn run_prompt() {
    loop {
        println!("->>> ");
        let mut line = String::new();
        io::stdin()
            .read_line(&mut line)
            .expect("[ERROR] Failed to read line");
        if line.trim().is_empty() {
            break;
        } else if line.trim() == "exit()" {
            break;
        }
        run_main(&line);
    }
}

fn run_file(filename: &str) -> Result<String, std::io::Error> {
    let contents = std::fs::read_to_string(filename).expect("[ERROR] Failed to read the file");
    println!("\x1b[0;34m[DEBUG] File contents:\n{}\x1b[0m", contents);
    run_main(&contents);
    return Ok(contents);
}

fn run_main(source: &str) {
    if IS_ERROR.load(Ordering::Relaxed) {
        std::process::exit(65);
    }

    // Init scanner
    let mut scanner = Scanner::new(source.to_string());

    scanner.scan_token();
    let tokens = &scanner.tokens;

    // for t in tokens {
    //     println!("{}", t.to_string());
    // }

    scanner.is_at_end();
    scanner.advance();

    // // Init tokens
    // let token = Token::new(TokenType::Main, "main".to_string(), 2);
    // println!("{}", token.to_string());
    // message_error(99, "This is a test error message");
}

/// ----------------------------------------------------------------#
/// ----------------------------------------------------------------#

fn message_error(line: i32, msg: &str) {
    IS_ERROR.store(true, Ordering::Relaxed);
    eprintln!("\x1b[1;91m[ERROR] {} at line {}\x1b[0m", msg, line);
}
