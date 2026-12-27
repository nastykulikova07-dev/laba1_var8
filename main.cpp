#include <cstdio>
#include "Lexer.h"
#include "Parser.h"
#include "SemanticAnalyzer.h"

int main() {
    printf("1. Start...\n");
    FILE* inFile = fopen("input.txt", "r");
    if (!inFile) {
        printf("Error: Cannot open input.txt\n");
        return 1;
    }

    FILE* outFile = fopen("output.txt", "w");
    if (!outFile) {
        printf("Error: Cannot open output.txt\n");
        fclose(inFile);
        return 1;
    }

    HashTable hashTable(1024);
    Lexer lexer(inFile, &hashTable);
    printf("2. Parser starting...\n");
    Parser parser(&lexer);
    parser.parse();
    parser.printResults(outFile);
    printf("3. Parser done.\n");
    lexer.printErrors(outFile);

    fclose(inFile);

    printf("4. Semantic starting...\n");
    SemanticAnalyzer semantic(parser.getAST());
    semantic.analyze();
    semantic.printResults(outFile);
    printf("5. Semantic done.\n");

    fclose(outFile);
    printf("6. All done! Check output.txt\n");

    printf("Press Enter to exit...\n");
    getchar();
    return 0;
}
/*
*1. 0 в начале
* int main() {
    int a;
    a = 007;
    return a;
}
2. 0 внутри
int main() {
    int a;
    a = 1020;
    a = 100;
    return a;
}
3. несколько чисел начинаются с 0
int main() {
    int a;
    a = 01;
    a = 00;
    a = 0123;
    return a;
}
4. присваивание необьявленной переменной
int main() {
    int a;
    x = 5;
    a = 1;
    return a;
}
5. пустые
int main() {
    a = 1;
    return a;
}

int main() {
    int a;
    return a;
}

int main() {
    int a;
    do {
    } while (a < 1)
    a = 2;
    return a;
}
6. число начинается с буквы
int main() {
    int a;
    a = 1abc;
    return a;
}
*/
/*
* ТЕСТЫ ПАРСЕРА:
* 
* 1. пропущена ;
* int main()
{
    int a, b;
    int c;

    a = 10
    b = 20;
    c = a + b + 2;

    return a;
}

2. пропущено выражение после =
int main()
{
    int a, b;
    int c;

    a = ;
    b = 20;
    c = a + b + 2;

    return a;
}

3. пропущен идентификатор при обьявлении
int main()
{
    int ;
    int c;
    int a, ;

    return a;
}

4. комбо ошибок
int main()
{
    int ;
    int c;
    int a, ;

    a = ;
    c = 10

    return a;
}

5. комбо ошибок 2
int main()
{
    int a, b;

    a = 10
    b = ;
    a = 20;

    return a;
}

6. пропущено после ретурн
int main()
{
    int a;

    a = 10;

    return ;
}

7. лишняя ;
int main()
{
    int a;

    a = 10;;

    return a;
}

8. код после ретурн
int main()
{
    int a;

    a = 10;

    return a;
    a = 20;
}

9. незакрытая скобка
int main()
{
    int a;

    a = (10 + 20 + 3;

    return a;
}

10. выражение не является оператором присваивания
int main()
{
    int a;

    a + 10;

    return a;
}

11. использование необьявленной переменной
int main()
{
    a = 10;

    return a;
}

12. пустой блок операторов
int main()
{
    int a;

    return a;
}

13. отсутствует ретурн
int main()
{
    int a;

    a = 10;
}

ТЕСТЫ СЕМАНТИКА:

1. необьявленная переменная справа
int main()
{
    int a;

    a = b + 5;

    return a;
}

2. необьявленная переменная в ретурне
int main()
{
    int a;

    a = 10;

    return c;
}

3. необьявленная переменная слева
int main()
{
    a = 10;

    return a;
}

4. повторное обьявление переменной
int main()
{
    int a, b;
    int b;

    a = 10;
    b = 20;

    return a;
}

5. много повторных обьявлений
int main()
{
    int a, a;
    int a;

    a = 10;

    return a;
}

6. комбо
int main()
{
    int a;
    int a;

    a = b + 10;

    return a;
}

7. внутри ду вайл
int main()
{
    int a;

    a = 0;
    do {
        a = a + c;
    } while (a < 10)

    return a;
}

8. комбо 2
int main()
{
    int a, b;
    int b;
    int c;

    a = 10;
    b = 20;
    c = (a + b) - 5;

    do {
        a = a + z;
        b = b - 1;
    } while (a < b)

    return c;
}
*/