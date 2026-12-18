# atv-mapa — Sistema de Gerenciamento de Biblioteca (Atividade MAPA)

Idioma / Language: [Português](#português) | [English](#english)

---

## Português

### Sobre
`atv-mapa` é um exercício acadêmico desenvolvido exclusivamente em **linguagem C (C11)** utilizando apenas bibliotecas padrão do C (`stdio.h`, `string.h`, `stdlib.h`, `time.h`, etc.), para a atividade **MAPA (Material de Avaliação Prática da Aprendizagem)** do curso de **Engenharia de Software** (*Linguagem e Técnicas de Programação* — UniCesumar).

O projeto implementa um **Sistema de Gerenciamento de Biblioteca** via linha de comando seguindo as regras funcionais e técnicas pré-existentes definidas no enunciado da disciplina.

### Requisitos Funcionais

1. **Cadastro de Livros**
   - Código do livro (inteiro)
   - Título (string até 100 caracteres)
   - Autor (string até 80 caracteres)
   - Editora (string até 60 caracteres)
   - Ano de publicação (inteiro)
   - Número de exemplares disponíveis (inteiro)
   - Status (disponível / emprestado)

2. **Cadastro de Usuários**
   - Matrícula (inteiro)
   - Nome completo (string até 100 caracteres)
   - Curso (string até 50 caracteres)
   - Telefone (string até 15 caracteres)
   - Data de cadastro (dia, mês, ano)

3. **Sistema de Empréstimos**
   - Código do empréstimo (inteiro)
   - Matrícula do usuário (inteiro)
   - Código do livro (inteiro)
   - Data do empréstimo (dia, mês, ano)
   - Data prevista de devolução (7 dias após o empréstimo)
   - Status (ativo / devolvido)

### Requisitos Técnicos

- **Parte 1 — Estruturas de Dados**: Definição de structs apropriadas para Livro, Usuário e Empréstimo armazenadas em vetores de structs, com funções de inicialização.
- **Parte 2 — Sistema de Menus e Controle de Fluxo**: Menu principal e submenus organizados por funcionalidade, utilizando estruturas condicionais e de repetição com validação de entrada.
- **Parte 3 — Funções Modulares**: Funções dedicadas com passagem de parâmetros adequada para cadastro de livros e usuários, empréstimo, devolução, pesquisa de livros (código, título ou autor), pesquisa de usuários (matrícula ou nome) e listagem de empréstimos ativos.
- **Parte 4 — Manipulação de Arquivos**: Persistência e carregamento automático em `livros.txt`, `usuarios.txt` e `emprestimos.txt`, além de backup automático dos dados.
- **Parte 5 — Funcionalidades Avançadas**: Relatório de livros mais emprestados, relatório de usuários com empréstimos em atraso, busca avançada com múltiplos critérios e sistema de renovação de empréstimos.

### Restrições e Entregáveis
- Desenvolvido exclusivamente em linguagem C utilizando apenas bibliotecas padrão (compilável sem erros no GCC / Dev-C++ ou similar).
- **Entregáveis**: Código-fonte completo comentado e organizado, além de Manual do Usuário explicando como utilizar cada funcionalidade.

### Estrutura do Projeto
```text
atv-mapa/
├── CMakeLists.txt   # Configuração de build CMake (C11)
├── main.c           # Código-fonte da aplicação
├── README.md        # Documentação do projeto (PT/EN)
├── CHANGELOG.md     # Registro de alterações (Keep a Changelog)
└── .gitignore       # Arquivos locais, de build e IDE ignorados
```

### Como Compilar e Executar

#### GCC
```bash
gcc -Wall -Wextra -std=c11 main.c -o atv-mapa
./atv-mapa
```

#### CMake
```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
./cmake-build-debug/untitled
```

> **Observação:** o `main.c` lê e grava `usuarios.txt`, `livros.txt` e `emprestimos.txt` em `../` (assumindo execução a partir de um subdiretório de build como `cmake-build-debug/`).

---

## English

### About
`atv-mapa` is an academic exercise developed exclusively in **C (C11)** using only standard C libraries (`stdio.h`, `string.h`, `stdlib.h`, `time.h`, etc.), created for the **MAPA (Material de Avaliação Prática da Aprendizagem)** assignment of the **Software Engineering** degree (*Linguagem e Técnicas de Programação* — UniCesumar).

The project implements a command-line **Library Management System** according to the pre-existing functional and technical rules defined by the assignment.

### Functional Requirements

1. **Book Registration**
   - Book code (`int`)
   - Title (`char[100]`)
   - Author (`char[80]`)
   - Publisher (`char[60]`)
   - Publication year (`int`)
   - Number of available copies (`int`)
   - Status (available / borrowed)

2. **User Registration**
   - Registration ID (`int`)
   - Full name (`char[100]`)
   - Course (`char[50]`)
   - Phone (`char[15]`)
   - Registration date (day, month, year)

3. **Lending System**
   - Lending code (`int`)
   - User registration ID (`int`)
   - Book code (`int`)
   - Loan date (day, month, year)
   - Expected return date (7 days after loan)
   - Status (active / returned)

### Technical Requirements

- **Part 1 — Data Structures**: Structs for Book, User, and Loan stored in struct arrays, with initialization functions.
- **Part 2 — Menus & Control Flow**: Main menu and organized submenus using conditional/loop structures and input validation.
- **Part 3 — Modular Functions**: Dedicated functions with proper parameter passing for registering books and users, lending, returning, searching books (code, title, author), searching users (ID, name), and listing active loans.
- **Part 4 — File Handling**: Persist and load data from `livros.txt`, `usuarios.txt`, and `emprestimos.txt`, plus automatic data backup.
- **Part 5 — Advanced Features**: Most-borrowed books report, overdue users report, multi-criteria advanced search, and loan renewal system.

### Constraints & Deliverables
- Developed exclusively in C using standard libraries only (compilable in GCC / Dev-C++ or similar).
- **Deliverables**: Commented and organized source code, plus a User Manual explaining how to use each feature.

### Project Structure
```text
atv-mapa/
├── CMakeLists.txt   # CMake build configuration (C11)
├── main.c           # Application source code
├── README.md        # Project documentation (PT/EN)
├── CHANGELOG.md     # Change history (Keep a Changelog)
└── .gitignore       # Ignored build, IDE, and local files
```

### Build & Run

#### GCC
```bash
gcc -Wall -Wextra -std=c11 main.c -o atv-mapa
./atv-mapa
```

#### CMake
```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
./cmake-build-debug/untitled
```

> **Note:** `main.c` reads and writes `usuarios.txt`, `livros.txt`, and `emprestimos.txt` in `../` (assuming execution from a build subdirectory such as `cmake-build-debug/`).
