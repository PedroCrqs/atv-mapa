# atv-mapa — Library Management System / Sistema de Gerenciamento de Biblioteca

> **Status:** Work in Progress (WIP) / Em desenvolvimento (protótipo inicial em C)

---

## English

### Overview
`atv-mapa` is a command-line Library Management System written in **C (C11)** as part of an academic MAPA assignment. It provides user registration, book inventory management, book lending and return tracking, basic search operations, and automatic persistence in semicolon-delimited `.txt` files.

> **Note:** The current implementation in [main.c](main.c) is an initial work-in-progress prototype. Core flows are implemented, while advanced features and input/error handling improvements are still pending.

### Features

#### Implemented
- **User Management**:
  - Register users (`user_name`, `course`, `user_phone`) with auto-incremented ID (`user_id`) and automatic registration date.
  - Search users by exact name or ID.
- **Book Inventory Management**:
  - Register books (`book_title`, `book_author`, `book_publisher`, `publication_year`, `available_books`) with auto-incremented ID (`book_id`) and registration date.
  - Search books by ID, exact title, or exact author.
- **Lending & Return**:
  - Register book loans with automatic 7-day return date calculation (`DAYS_OF_LENDING = 604800` seconds).
  - Return books by lending ID, updating book and lending statuses.
- **Text-File Persistence**:
  - Automatic loading on startup (`init_system`) and saving/updating to `../usuarios.txt`, `../livros.txt`, and `../emprestimos.txt` using `;` as delimiter.

#### Pending / Planned
- Support for multi-word inputs with spaces (replacing `scanf("%s", ...)` with `fgets`).
- Proper stock decrement/increment on `available_books` during lending and return.
- Robust error handling and not-found feedback for search functions and invalid IDs.
- Listing all users, books, and active loans.
- Loan renewal (+7 days) and overdue calculation/reports.
- Advanced multi-criteria search and most-borrowed books report.
- Automatic backup file generation.

### Project Structure
```text
atv-mapa/
├── CMakeLists.txt   # CMake build configuration (C11)
├── main.c           # Core application source code
├── README.md        # Bilingual project documentation (EN/PT)
├── CHANGELOG.md     # Bilingual changelog (Keep a Changelog)
└── .gitignore       # Ignored build, IDE, and local reference folders
```

### Build & Run

#### Using GCC
```bash
gcc -Wall -Wextra -std=c11 main.c -o atv-mapa
./atv-mapa
```

#### Using CMake
```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
./cmake-build-debug/untitled
```

*(Note: `main.c` reads and writes `usuarios.txt`, `livros.txt`, and `emprestimos.txt` relative to `../` when executed from a build subdirectory such as `cmake-build-debug/`.)*

---

## Português

### Visão Geral
O `atv-mapa` é um Sistema de Gerenciamento de Biblioteca via linha de comando escrito em **C (C11)** para a atividade acadêmica MAPA. Ele contempla cadastro de usuários, controle de acervo de livros, registro de empréstimos e devoluções, pesquisas básicas e persistência automática em arquivos `.txt` separados por ponto e vírgula (`;`).

> **Observação:** A implementação atual em [main.c](main.c) é um protótipo inicial em desenvolvimento. Os fluxos principais estão implementados, enquanto recursos avançados e melhorias de validação/tratamento de erros ainda estão pendentes.

### Funcionalidades

#### Implementadas
- **Gestão de Usuários**:
  - Cadastro de usuários (`user_name`, `course`, `user_phone`) com matrícula sequencial automática (`user_id`) e data de cadastro automática.
  - Pesquisa de usuários por nome exato ou matrícula.
- **Gestão do Acervo de Livros**:
  - Cadastro de livros (`book_title`, `book_author`, `book_publisher`, `publication_year`, `available_books`) com código sequencial automático (`book_id`) e data de cadastro.
  - Pesquisa de livros por ID, título exato ou autor exato.
- **Empréstimos e Devoluções**:
  - Registro de empréstimos com cálculo automático da data de devolução para 7 dias (`DAYS_OF_LENDING = 604800` segundos).
  - Devolução de livros por ID do empréstimo, atualizando os status do livro e do empréstimo.
- **Persistência em Arquivos Texto**:
  - Carregamento automático na inicialização (`init_system`) e gravação/atualização em `../usuarios.txt`, `../livros.txt` e `../emprestimos.txt` com delimitador `;`.

#### Pendentes / Planejadas
- Suporte a entradas com espaços (substituir `scanf("%s", ...)` por `fgets`).
- Controle de quantidade de exemplares (`available_books`) ao emprestar e devolver livros.
- Tratamento de erros e retorno adequado quando usuário ou livro não forem encontrados.
- Listagem completa de usuários, livros e empréstimos ativos.
- Renovação de empréstimos (+7 dias) e relatórios de atrasos e livros mais emprestados.
- Busca avançada por múltiplos critérios e geração automática de backups.

### Estrutura do Projeto
```text
atv-mapa/
├── CMakeLists.txt   # Configuração de build CMake (C11)
├── main.c           # Código-fonte principal da aplicação
├── README.md        # Documentação bilíngue do projeto (EN/PT)
├── CHANGELOG.md     # Registro de alterações bilíngue (Keep a Changelog)
└── .gitignore       # Pastas de build, IDE e referências locais ignoradas
```

### Como Compilar e Executar

#### Via GCC
```bash
gcc -Wall -Wextra -std=c11 main.c -o atv-mapa
./atv-mapa
```

#### Via CMake
```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
./cmake-build-debug/untitled
```

*(Observação: o `main.c` lê e grava `usuarios.txt`, `livros.txt` e `emprestimos.txt` em `../`, assumindo execução a partir de um subdiretório de build como `cmake-build-debug/`.)*
