# Limitações e objetivos futuros

Esta página reúne limitações conhecidas e direções de evolução da Hurtip.

Os itens apresentados aqui não devem ser confundidos com funcionalidades já implementadas.

## Arrays

Os seguintes recursos ainda não estão implementados:

- Métodos `push()`, `pop()`, `remove()` e `contains()`.
- Iteração com `for` diretamente sobre arrays.
- Concatenação de arrays.
- Comparação estrutural.

Para consultar os recursos já disponíveis, veja [Arrays](../arrays.md).

## Funções e escopos

- Closures.
- Captura de ambientes léxicos.
- Modelo lexical completo de escopos.

## Bibliotecas

- Carregamento dinâmico de bibliotecas.
- API pública para bibliotecas de terceiros.

## Estruturas de controle

A evolução das estruturas de controle poderá incluir novos recursos conforme as necessidades da linguagem forem definidas e implementadas.

## Entrada e saída de dados

A implementação atual utiliza diretamente os fluxos padrão
e possui leitura síncrona e bloqueante.

Possibilidades de evolução:

- Abstração dos fluxos de entrada e saída.
- Centralização das funções internas.
- Integração com outros ambientes de execução.
- Acesso explícito a funções internas sobrepostas.

Essas possibilidades ainda dependem de avaliação arquitetural.

Consulte [Entrada e saída de dados](console-io.md)
para conhecer os recursos atualmente disponíveis.

## Objetivos de evolução

A Hurtip também possui objetivos de pesquisa e desenvolvimento relacionados a:

- Exploração de interpretação e compilação.
- Integração com bibliotecas externas.
- Recursos de baixo nível.
- Possíveis aplicações em sistemas embarcados.
- Eficiência e simplicidade de implementação.

Esses objetivos representam direções futuras do projeto e não significam que o suporte a hardware ou dispositivos embarcados já esteja disponível.

## Documentação relacionada

- [Recursos implementados](../features.md)
- [Arquitetura](../architecture.md)
- [Referência da linguagem](../language-reference.md)
