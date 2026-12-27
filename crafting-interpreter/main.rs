use std::io;

#[derive(Debug)]
enum TokenType{
    IDENTIFIER
    , NUMBER
    , LEFT_PAREN
    , RIGHT_PAREN
    , LEFT_BRACE
    , RIGHT_BRACE

    , RETURN
    , FN
    , MAIN
    , EOF
}

#[derive(Debug)]
struct Token {
    token_type: TokenType,
    lexeme: String,
    line: i32,
}

impl Token {
    fn new(token_type: TokenType, lexeme: String, line: i32) -> Self{
        Self {
            token_type,
            lexeme,
            line,
        }
    }
}

fn main() {
    println!("Crafting Interpreter");

    let mut args = String::new();
    io::stdin()
        .read_line(&mut args)
        .expect("Failed to read arguments");

    let arg: Vec<&str> = args.split_whitespace().collect();
    println!("");

    if arg.len() > 1 {
        println!("crafing-interpreter [script]");
        std::process::exit(64);
    } else if arg.len() == 1 {
        let result = run_file(arg.get(0).unwrap());
    } else {
        run_prompt();
    }

    // println!("Arguments: {args}\n{}", arg.len());
}

fn run_prompt() {
    loop {
        println!("> ");
        let mut line = String::new();
        io::stdin().read_line(&mut line).expect("Failed to read line");
        if line.trim().is_empty(){
            break;
        }
        run_main(&line);
    }
}

fn run_file(filename: &str) -> Result<String, std::io::Error> {
    let contents = std::fs::read_to_string(filename).expect("Failed to read the file");
    println!("[DEBUG] File contents:\n{}", contents);
    run_main(&contents);
    return Ok(contents);
}

fn run_main(source: &str)
{
    // Init scanner
    // Init tokens
    let token = Token::new(TokenType::MAIN, "main".to_string(), 2);
    println!("[DEBUG] Token: {:?}", token);
}
