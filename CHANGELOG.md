# Changelog

All notable changes to this project will be documented in this file.
Todas as alterações notáveis deste projeto serão documentadas neste arquivo.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [Unreleased]

### Added (EN)
- Initial C11 project setup with `CMakeLists.txt` and `main.c` prototype.
- Core data structures (`Book`, `User`, `BookLending`) and in-memory arrays.
- Date/time helpers (`get_time_now`, `get_return_date`) with a 7-day lending period (`DAYS_OF_LENDING`).
- Semicolon-delimited `.txt` persistence (`init_system`, `save_user_file`, `save_book_file`, `save_lending_file`, `update_file`) for `usuarios.txt`, `livros.txt`, and `emprestimos.txt`.
- User registration and exact search by name or ID.
- Book registration, lending registration, book return, and exact search by ID, title, or author.
- Interactive CLI menus for users, books, and searches.
- Bilingual `README.md` and `CHANGELOG.md` documentation, plus `.gitignore` configuration.

### Adicionado (PT)
- Configuração inicial do projeto em C11 com `CMakeLists.txt` e protótipo em `main.c`.
- Estruturas de dados principais (`Book`, `User`, `BookLending`) e vetores em memória.
- Funções auxiliares de data/hora (`get_time_now`, `get_return_date`) com prazo de empréstimo de 7 dias (`DAYS_OF_LENDING`).
- Persistência em arquivos `.txt` delimitados por ponto e vírgula (`init_system`, `save_user_file`, `save_book_file`, `save_lending_file`, `update_file`) para `usuarios.txt`, `livros.txt` e `emprestimos.txt`.
- Cadastro de usuários e pesquisa exata por nome ou matrícula.
- Cadastro de livros, registro de empréstimos, devolução de livros e pesquisa exata por ID, título ou autor.
- Menus interativos via CLI para usuários, livros e pesquisas.
- Documentação bilíngue (`README.md` e `CHANGELOG.md`) e configuração do `.gitignore`.
