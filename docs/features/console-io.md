# Entrada e saída de dados

A Hurtip oferece três funções internas para interação com o terminal:
read(), write() e view().

Essas funções estão disponíveis diretamente no interpretador e não
necessitam de importação.

## 1. Função view()

Exibe valores no terminal e adiciona uma quebra de linha ao final.

    view("Hello, Hurtip!")
    view("Version:", 1)

Características:

- Aceita zero ou múltiplos argumentos.
- Separa os argumentos por espaços.
- Aceita todos os tipos de valores suportados.
- Adiciona uma quebra de linha.
- Retorna uma string vazia.

## 2. Função write()

Exibe valores sem adicionar automaticamente uma quebra de linha.

    write("Hello, ")
    write("Hurtip!")

Características:

- Aceita zero ou múltiplos argumentos.
- Utiliza a mesma formatação de valores do view().
- Separa os argumentos por espaços.
- Não adiciona uma quebra de linha.
- Realiza o flush da saída.
- Retorna uma string vazia.

## 3. Função read()

Permite receber uma linha de texto pela entrada padrão.

    create name = read()
    view(name)

Também permite apresentar uma mensagem antes da leitura.

    create name = read("Digite seu nome: ")
    view("Olá,", name)

Características:

- Aceita zero ou um argumento.
- Aceita qualquer tipo de valor suportado como mensagem.
- Avalia o argumento uma única vez.
- Exibe a mensagem sem adicionar uma quebra de linha.
- Disponibiliza a mensagem antes de aguardar a entrada.
- Retorna uma string quando a leitura for bem-sucedida.
- Preserva os espaços da entrada.
- Aceita linhas vazias.
- Não realiza conversão numérica automática.

## 4. Conversão de valores

Os valores recebidos pelo read() são strings.

A biblioteca string pode ser utilizada para converter entradas
textuais em valores numéricos.

    import "string"

    create input = read("Digite um número: ")
    create number = string.toNumber(input)

    view(number * 2)

## 5. Utilização conjunta

As funções podem ser combinadas para criar programas interativos.

    write("Digite seu nome: ")
    create name = read()

    write("Bem-vindo, ")
    view(name)

## 6. Tratamento de erros

A função read() gera um erro de execução quando:

- Recebe mais de um argumento.
- A leitura da entrada padrão falha.
- O fim da entrada (EOF) é alcançado sem obter uma linha.

Uma linha vazia é uma entrada válida e retorna uma string vazia.

Uma última linha sem quebra de linha também pode ser lida normalmente.

## 7. Function Shadowing

As funções internas podem ser sobrepostas por funções declaradas
pelo usuário, respeitando as regras de resolução de funções.

    function read(message)
    {
        return "Custom: " + message
    }

    view(read("Hurtip"))

Nesse exemplo, a função declarada pelo usuário possui prioridade
sobre a função interna read().

Consulte a referência da linguagem para conhecer as regras de
resolução de funções.

## 8. Implementação

As funções são implementadas diretamente no interpretador.

A saída utiliza std::cout e a entrada utiliza std::getline()
com std::cin.

A formatação dos valores é compartilhada entre as funções,
evitando duplicação de código.

A implementação não exige alterações no lexer, parser, AST
ou sistema de tipos.

## 9. Limitações atuais

- A entrada é síncrona e bloqueante.
- A implementação utiliza diretamente os fluxos padrão.
- Não oferece entrada assíncrona.
- Não oferece leitura individual de teclas.
- Não oferece acesso explícito a funções internas sobrepostas.

A abstração dos fluxos de entrada e saída poderá ser avaliada
conforme a arquitetura da linguagem evoluir.
