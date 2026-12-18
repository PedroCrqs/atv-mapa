#include <stdio.h>
#include <time.h>
#include <string.h>
#define DAYS_OF_LENDING 604800 //7 dias em segundos

// STRUCTS

typedef struct {
    int book_id; // código do livro
    char book_title[100];
    char book_author[80];
    char book_publisher[60];
    int publication_year;
    int available_books;
    int status; // 1 para disponível, 0 para não-disponível (emprestado)
    int register_day;
    int register_month;
    int register_year;
} Book; // Definição da struct de livros

typedef struct {
    int user_id; // matrícula
    char user_name[100];
    char course[50];
    char user_phone[16];
    int register_day;
    int register_month;
    int register_year;
} User; // Definição da struct de usuários

typedef struct {
    int lending_id; // código do empréstimo
    int user_id;
    int book_id;
    int lending_day;
    int lending_month;
    int lending_year;
    int return_day;
    int return_month;
    int return_year;
    int status; // 1 para ativo, 0 para devolvido, 2 para atrasado
} BookLending; // Definição da struct de empréstimo de livros

// Vetores de structs
User user[100];
Book book[100];
BookLending lending[400];

// Variáveis globais
int user_len = 0; // Controle de usuários cadastrados
int book_len = 0; // ... Livros cadastrados
int lending_len = 0; // ... Empréstimos cadastrados
int day;
int month;
int year;

// FUNÇÕES

// HORA
void get_time_now(){
    time_t rawtime;
    struct tm * timeinfo;

    time (&rawtime);
    timeinfo = localtime (&rawtime);
    day = timeinfo->tm_mday;
    month = timeinfo->tm_mon + 1;
    year = timeinfo->tm_year + 1900;

} // Função para capturar o dia/mês/ano de hoje

void get_return_date(int lending_id) {
    time_t rawtime;
    struct tm * timeinfo;
    time_t return_date = time(&rawtime) + DAYS_OF_LENDING;
    timeinfo = localtime (&return_date);
    lending[lending_id].return_day = timeinfo->tm_mday;
    lending[lending_id].return_month = timeinfo->tm_mon + 1;
    lending[lending_id].return_year = timeinfo->tm_year + 1900;
} // Calcular data de devolução a partir de data do empréstimo

// MANIPULAÇÃO DE ARQUIVOS

void save_user_file(int user_id) {
    FILE *arq = fopen("../usuarios.txt", "a");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    fprintf(arq,"%d;%s;%s;%s;%d/%d/%d\n",
        user_id, user[user_id].user_name, user[user_id].course, user[user_id].user_phone, user[user_id].register_day, user[user_id].register_month, user[user_id].register_year);

    fclose(arq);
}

void save_book_file(int book_id) {
    FILE *arq = fopen("../livros.txt", "a");
    char book_status[15];

    if (arq == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    if (book[book_id].status == 1) {
        strcpy(book_status, "Disponível");
    } else {
        strcpy(book_status, "Indisponível");
    }

    fprintf(arq,"%d;%s;%s;%s;%d;%d;%s;%d/%d/%d;\n",
        book_id, book[book_id].book_title, book[book_id].book_author, book[book_id].book_publisher, book[book_id].publication_year,
        book[book_id].available_books, book_status, book[book_id].register_day, book[book_id].register_month, book[book_id].register_year);

    fclose(arq);
}

void save_lending_file(int lending_id) {
    char lending_status[15];

    FILE *arq = fopen("../emprestimos.txt", "a");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    if (lending[lending_id].status == 1) {
        strcpy(lending_status, "Emprestado");
    } else if (lending[lending_id].status == 2) {
        strcpy(lending_status, "Atrasado");
    } else {
        strcpy(lending_status, "Devolvido");
    }

    fprintf(arq,"%d;%d;%d;%d/%d/%d;%d/%d/%d;%s;\n",
        lending_id, lending[lending_id].user_id, lending[lending_id].book_id,
        lending[lending_id].lending_day, lending[lending_id].lending_month, lending[lending_id].lending_year,
        lending[lending_id].return_day, lending[lending_id].return_month, lending[lending_id].return_year, lending_status);

    fclose(arq);
}

void update_file(char file_name[15]) {
    int file_len;
    int i = 0;

    if (strcmp(file_name, "usuarios.txt") == 0) {
        remove("../usuarios.txt");
        file_len = user_len;
        for (i;i<file_len;i++) {
            save_user_file(i);
        }
    } else if (strcmp(file_name, "livros.txt") == 0) {
        remove("../livros.txt");
        file_len = book_len;

        for (i;i<file_len;i++) {
            save_book_file(i);
        }
    } else {
        remove("../emprestimos.txt");
        file_len = lending_len;

        for (i;i<file_len;i++) {
            save_lending_file(i);
        }
    }
} // Apaga o arquivo .txt e recria ele com base nas informações gravadas na memória principal

int init_system() {
    FILE *arq = fopen("../usuarios.txt", "r");
    FILE *arq2 = fopen("../livros.txt", "r");
    FILE *arq3 = fopen("../emprestimos.txt", "r");

    if (arq == NULL) {
        printf("Nenhum usuário registrado.");
    } else {
        int user_loop = 7;

        while (user_loop == 7) {
            int user_id;
            char user_name[100];
            char course[50];
            char user_phone[16];
            int register_day;
            int register_month;
            int register_year;

            // função fscaf retorna um numero inteiro com o numero de variáveis armazenadas,
            // caso não exista mais linhas no .txt, ele retorna um numero diferente de 7,
            // encerrando o ciclo
            user_loop = fscanf(arq, "%d;%[^;];%[^;];%[^;];%d/%d/%d\n"
                , &user_id, user_name, course, user_phone, &register_day, &register_month, &register_year);

            if (user_loop != 7) break;

            user[user_id].user_id = user_id;
            strcpy(user[user_id].user_name, user_name);
            strcpy(user[user_id].course, course);
            strcpy(user[user_id].user_phone, user_phone);
            user[user_id].register_day = register_day;
            user[user_id].register_month = register_month;
            user[user_id].register_year = register_year;
            user_len++;
        }
        fclose(arq);
    }

    if (arq2 == NULL) {
        printf("Nenhum livro registrado.");
    } else {
        int book_loop = 10;

        while (book_loop == 10) {
            int book_id;
            char book_title[100];
            char book_author[80];
            char book_publisher[60];
            int publication_year;
            int available_books;
            char statusSTR[20];
            int status;
            int register_day;
            int register_month;
            int register_year;

            book_loop = fscanf(arq2, "%d;%[^;];%[^;];%[^;];%d;%d;%[^;];%d/%d/%d\n",
                &book_id, book_title, book_author, book_publisher, &publication_year, &available_books, statusSTR, &register_day, &register_month, &register_year);

            if (book_loop != 10) break;
            if (strcmp(statusSTR, "Disponível") == 0) {
                status = 1;
            } else status = 0;

            book[book_id].book_id = book_id;
            strcpy(book[book_id].book_title, book_title);
            strcpy(book[book_id].book_author, book_author);
            strcpy(book[book_id].book_publisher, book_publisher);
            book[book_id].publication_year = publication_year;
            book[book_id].available_books = available_books;
            book[book_id].status = status;
            book[book_id].register_day = register_day;
            book[book_id].register_month = register_month;
            book[book_id].register_year = register_year;
            book_len++;
        }
        fclose(arq2);
    }

    if (arq3 == NULL) {
        printf("Nenhum empréstimo registrado.");
    } else {
        int lending_loop = 10;

        while (lending_loop == 10) {
            int lending_id; // código do empréstimo
            int user_id;
            int book_id;
            int lending_day;
            int lending_month;
            int lending_year;
            int return_day;
            int return_month;
            int return_year;
            char statusSTR[20];
            int status;

            lending_loop = fscanf(arq3, "%d;%d;%d;%d/%d/%d;%d/%d/%d;%[^;]\n",
                &lending_id, &user_id, &book_id, &lending_day, &lending_month, &lending_year, &return_day, &return_month, &return_year, statusSTR);

            if (lending_loop != 10) break;
            if (strcmp(statusSTR, "Emprestado") == 0) {
                status = 1;
            } else if (strcmp(statusSTR, "Atrasado") == 0) {
                status = 2;
            } else status = 0;

            lending[lending_id].lending_id = lending_id;
            lending[lending_id].user_id = user_id;
            lending[lending_id].book_id = book_id;
            lending[lending_id].lending_day = lending_day;
            lending[lending_id].lending_month = lending_month;
            lending[lending_id].lending_year = lending_year;
            lending[lending_id].return_day = return_day;
            lending[lending_id].return_month = return_month;
            lending[lending_id].return_year = return_year;
            lending[lending_id].status = status;
            lending_len++;
        }
        fclose(arq3);
    }
    
    return 0;
}  // Carregar persistência em .txt para o sistema

// Função para cadastro de novo usuário
int register_user(char user_name[100], char course[50], char user_phone[16]) {
    user[user_len].user_id = user_len;
    strcpy(user[user_len].user_name, user_name);
    strcpy(user[user_len].course, course);
    strcpy(user[user_len].user_phone, user_phone);
    user[user_len].register_day = day;
    user[user_len].register_month = month;
    user[user_len].register_year = year;

    save_user_file(user_len);
    return user_len++;
}

// Função para cadastrar livro
int register_book(char book_title[100], char book_author[80], char book_publisher[60], int publication_year, int available_books) {
    book[book_len].book_id = book_len;
    strcpy(book[book_len].book_title, book_title);
    strcpy(book[book_len].book_author, book_author);
    strcpy(book[book_len].book_publisher, book_publisher);
    book[book_len].publication_year = publication_year;
    book[book_len].available_books = available_books;
    book[book_len].register_day = day;
    book[book_len].register_month = month;
    book[book_len].register_year = year;
    book[book_len].status = 1;

    save_book_file(book[book_len].book_id);
    return book_len++;
}

// Função para registrar o aluguel de livros
int register_book_lending(int user_id, int book_id) {
    lending[lending_len].lending_id = lending_len;
    lending[lending_len].user_id = user_id;
    lending[lending_len].book_id = book_id;
    lending[lending_len].lending_day = day;
    lending[lending_len].lending_month = month;
    lending[lending_len].lending_year = year;
    get_return_date(lending_len);
    lending[lending_len].status = 1;
    book[book_id].status = 0; // ajustar de acordo com o tamanho do arsenal

    update_file("livros.txt");
    save_lending_file(lending_len);
    lending_len++;
}

// Função para devolver o livro
void return_book(int lending_id) {
    int book_id = lending[lending_id].book_id;
    // int user_id = lending[lending_id].user_id;
    book[book_id].status = 1;
    lending[lending_id].status = 0;

    update_file("livros.txt");
    update_file("emprestimos.txt");
}

// PESQUISA

// Funções de pesquisa de livro
Book search_book_by_id(int book_id) {
    return book[book_id];
}

Book search_book_by_title(char book_title[100]) {
    int i;
    for (i=0; i < book_len; i++) {
        if (strcmp(book[i].book_title, book_title) == 0) {
            return book[i];
        }
    }
    printf("Book not found!"); //remover e construir tratamento de erro

}

Book search_book_by_author(char book_author[80]) {
    int i;
    for (i=0; i < book_len; i++) {
        if (strcmp(book[i].book_author, book_author) == 0) {
            return book[i];
        }
        printf("Book not found!"); //remover e criar tratamento de erro
    }
}

// Funções de pesquisa usuário
User search_user_by_name(char user_name[100]) {
    int i;
    for (i=0; i < user_len; i++) {
        if (strcmp(user[i].user_name, user_name) == 0) {
            return user[i];
        }
        printf("User not found!"); // ...
    }
}

User search_user_by_id(int user_id) {
    return user[user_id];
}

void show_book(Book book) {
    char status[20];

    if (book.status == 1) {
        strcpy(status, "Disponível");
    } else {
        strcpy(status, "Não disponível");
    }

    printf("Título do livro: %s\n, Autor: %s\n, Editora: %s\n, Ano de publicação: %d\n, Livros disponíveis: %d\n, "
           "Status: %s\n, Registrado em: %d/%d/%d\n.", book.book_title, book.book_author, book.book_publisher,
           book.publication_year, book.available_books, status, book.register_day, book.register_month, book.register_year);
}

char mainMenu[250] = "Bem vindo ao Sistema de Locação de Livros!\nAperte o botão correspondente para selecionar a opção:\n"
                     "1. Menu do usuário.\n2. Menu dos livros\n3. Sair.\n";
char userMenu[250] = "Bem vindo ao Menu de Usuário!\nAperte o botão correspondente para selecionar a opção:\n"
                     "1. Cadastrar novo usuário\n2. Pesquisar usuário por nome.\n3. Pesquisar usuário por matrícula.\n4. Voltar ao menu principal.\n";
char newUser[100] = "Digite, em ordem, o nome do usuário, curso e telefone, respectivamente: \n";
char bookMenu[250] = "Bem vindo ao Menu do Acervo de Livros!\nAperte o botão correspondente para selecionar a opção:\n"
                     "1. Cadastrar novo livro.\n2. Cadastrar novo empréstimo.\n3. Devolver livro.\n4. Pesquisar livro.\n5. Voltar ao menu principal.\n";
char searchMenu[250] = "1. Pesquisar livro por autor.\n2. Pesquisar livro por título.\n3. Pesquisar livro por ID.\n4. Voltar.\n";


int main(void)
    {
        int container_menu = 1;
        int main_menu = 1;
        int book_menu = 0;
        int user_menu = 0;
        int choise;

        init_system();

        while (container_menu) {
            while (main_menu) {
                get_time_now();

                printf("%s", mainMenu);
                scanf("%d", &choise);

                switch (choise) {
                    case 1: {
                        user_menu = 1;
                        main_menu = 0;
                        break;
                    }
                    case 2: {
                        book_menu = 1;
                        main_menu = 0;
                        break;
                    }
                    case 3: {
                        main_menu = 0;
                        container_menu = 0;
                        break;
                    }
                }
            }
            while (user_menu) {
                printf("%s", userMenu);
                scanf("%d", &choise);

                switch (choise) {
                    case 1: {
                        char user_name[100];
                        char course[50];
                        char user_phone[16];

                        printf("%s", newUser);
                        printf("Nome de usuário: \n");
                        scanf("%s", user_name);
                        printf("Curso: \n");
                        scanf("%s", course);
                        printf("Telefone: \n");
                        scanf("%s", user_phone);

                        register_user(user_name, course, user_phone);


                        user_menu = 0;
                        main_menu = 1;
                        break;
                    } //UI para cadastro de novo usuário
                    case 2: {
                        char user_name[100];

                        printf("Digite o nome do usuário que deseja pesquisar: \n");
                        scanf("%s", user_name);

                        User searched_user = search_user_by_name(user_name);
                        printf("Usuário: %s, Matrícula: %d, Curso: %s, Telefone: %s.\n", searched_user.user_name, searched_user.user_id, searched_user.course, searched_user.user_phone);
                        break;
                    } //... pesquisa por nome
                    case 3: {
                        int user_id;

                        printf("Digite a matrícula do usuário que deseja pesquisar: \n");
                        scanf("%d", &user_id);

                        User searched_user = search_user_by_id(user_id);
                        printf("Usuário: %s, Matrícula: %d, Curso: %s, Telefone: %s.", searched_user.user_name, searched_user.user_id, searched_user.course, searched_user.user_phone);

                        break;
                    } //... pesquisa por matrícula
                    case 4: {
                        user_menu = 0;
                        main_menu = 1;
                        break;
                    }
                }
            }
            while (book_menu) {
                 printf("%s", bookMenu);
                 scanf("%d", &choise);

                 switch (choise) {
                     case 1: {
                        char book_title[100];
                        char book_author[80];
                        char book_publisher[60];
                        int publication_year;
                        int available_books;

                        printf("Digite o título do livro: \n");
                        scanf("%s", book_title);
                        printf("Digite o nome do autor: \n");
                        scanf("%s", book_author);
                        printf("Digite o nome da editora: \n");
                        scanf("%s", book_publisher);
                        printf("Digite o ano de publicação: \n");
                        scanf("%d", &publication_year);
                        printf("Digite a quantidade de livros a serem cadastrados: \n");
                        scanf("%d", &available_books);

                        register_book(book_title, book_author, book_publisher, publication_year, available_books);
                        break;
                 } // Cadastro de livro
                     case 2: {
                         int user_id;
                         int book_id;

                         printf("Digite a matrícula do usuário que deseja efetuar novo empréstimo: \n");
                         scanf("%d", &user_id);
                         printf("Digite o código do livro: \n");
                         scanf("%d", &book_id);

                         register_book_lending(user_id, book_id);
                         break;
                     } // Empréstimo
                     case 3: {
                         int id;

                         printf("Digite o ID do empréstimo: \n");
                         scanf("%d", &id);

                         return_book(id);
                         printf("Livro devolvido com sucesso!\n");
                         break;
                     } // Devolução
                     case 4: {
                         printf(searchMenu);
                         scanf("%d", &choise);

                         switch (choise) {
                             case 1: {
                                 char author[80];
                                 printf("Digite o nome do autor: \n");
                                 scanf("%s", author);

                                 show_book(search_book_by_author(author));
                                 break;
                             }
                             case 2: {
                                 char title[100];
                                 printf("Digite o nome do titulo: \n");
                                 scanf("%s", title);

                                 show_book(search_book_by_title(title));
                                 break;
                             }
                             case 3: {
                                 int id;
                                 printf("Digite o ID do livro: \n");
                                 scanf("%d", &id);

                                 show_book(search_book_by_id(id));
                                 break;
                             }
                             case 4: {
                                 break;
                             }
                         }
                         break;
                     } // Pesquisa
                     case 5: {
                         book_menu = 0;
                         main_menu = 1;
                         break;
                     } // Retorno
                 }
             }
        }

        // printf("Usuário: %s, Curso: %s, Telefone: %s.", user[0].user_name, user[0].course, user[0].user_phone);
        return 0;
    }



