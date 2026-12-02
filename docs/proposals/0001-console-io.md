# 0001 — Console I/O

**Status:** Em desenvolvimento\
**Branch:** `feature/console-io`\
**Categoria:** Runtime / Built-in Functions\
**Data:** 02/12/2026

## 1. Objetivo

Expandir os recursos de entrada e saída de dados da Hurtip por meio das funções
internas `read()` e `write()`, complementando a função `view()` existente.

O objetivo é permitir a criação de programas interativos e oferecer maior
controle sobre a saída de dados no terminal.

## 2. Decisão arquitetural

Nesta etapa, as funções serão implementadas diretamente no interpretador,
seguindo o mecanismo existente do `view()` e compartilhando a infraestrutura de
avaliação de expressões e formatação de valores.

A entrada de dados utilizará `std::getline()`, enquanto a saída continuará
utilizando `std::cout`.

Essa abordagem foi escolhida para:

- Preservar a simplicidade da arquitetura atual.
- Evitar duplicação de código.
- Facilitar a implementação e manutenção.
- Evitar alterações no lexer, parser, AST e sistema de tipos.
- Manter a compatibilidade multiplataforma sem dependências externas.

## 3. Especificação

### view()

Função existente responsável por exibir valores e adicionar uma quebra de linha.

```hurtip
view("Olá")
view("Mundo")
```

Seu comportamento atual deverá ser preservado.

### read()

Função responsável pela entrada de dados.

- Aceitar zero ou um argumento.
- Aceitar qualquer tipo de valor suportado como mensagem.
- Retornar sempre uma string.
- Preservar os espaços da entrada.
- Permitir entradas vazias.
- Exibir a mensagem sem adicionar uma quebra de linha.
- Garantir a exibição da mensagem antes de aguardar a entrada.
- Tratar argumentos inválidos e falhas de leitura, incluindo EOF.
- Funcionar sem necessidade de importação.

```hurtip
create name = read("Digite seu nome: ")
view("Olá,", name)
```

### write()

Função responsável pela saída de dados sem adicionar automaticamente uma quebra
de linha.

- Aceitar zero ou múltiplos argumentos.
- Aceitar todos os tipos de valores suportados.
- Utilizar a mesma formatação e separação de argumentos do `view()`.
- Garantir a exibição imediata dos valores.
- Retornar uma string vazia, seguindo o comportamento do `view()`.
- Funcionar sem necessidade de importação.

```hurtip
write("Olá ")
write("Mundo")
```

### Utilização conjunta

```hurtip
write("Digite seu nome: ")
create name = read()

view("Olá,", name)
```

As três funções possuem responsabilidades distintas, oferecendo simplicidade
para iniciantes e maior controle para programadores experientes.

## 4. Escopo da branch

- [ ] Implementar a função interna `read()`.
- [ ] Implementar a função interna `write()`.
- [ ] Compartilhar a infraestrutura de formatação de valores.
- [ ] Preservar o comportamento existente do `view()`.
- [ ] Implementar validação e tratamento de erros.
- [ ] Verificar conflitos com funções declaradas pelo usuário.
- [ ] Criar testes automatizados.
- [ ] Validar a implementação em Linux e Windows.
- [ ] Atualizar a documentação da linguagem.
- [ ] Integrar à branch `main`.

## 5. Limitações atuais

A implementação utilizará diretamente os fluxos padrão `std::cin` e `std::cout`,
mantendo a entrada síncrona e bloqueante.

Essa abordagem atende às necessidades atuais da Hurtip, mas limita a
flexibilidade para integração com outros ambientes de execução.

## 6. Estratégia futura

Conforme a linguagem evoluir, deverá ser avaliada a possibilidade de:

- Centralizar as funções internas em um `BuiltinRegistry`.
- Criar um componente dedicado à entrada e saída (`Runtime I/O`).
- Abstrair os fluxos de entrada e saída.
- Reduzir o acoplamento entre o interpretador e o terminal.
- Facilitar integrações com interfaces gráficas, sistemas embarcados e
  aplicações externas.
- Integrar essa arquitetura à evolução do sistema de bibliotecas.

Essas possibilidades deverão ser consideradas nas próximas decisões
arquiteturais, mas não fazem parte do escopo desta branch.

## 7. Considerações finais

A prioridade desta implementação é ampliar os recursos da linguagem de maneira
confiável, eficiente e de baixa complexidade, evitando abstrações prematuras sem
comprometer sua evolução futura.
