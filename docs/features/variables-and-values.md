# Variáveis e valores

Esta seção apresenta o sistema de variáveis e os tipos de valores utilizados pelo runtime da Hurtip.

## Variáveis

A palavra-chave `create` é utilizada para declarar variáveis.

```hurtip
create name = "Hurtip"
create age = 24
create is_active = true
```

Também é possível atualizar o valor de uma variável já declarada.

```hurtip
create counter = 0

counter = counter + 1
counter = counter + 1

view(counter)
```

## Tipos suportados

| Tipo | Exemplo | Representação interna |
|---|---|---|
| Texto | `"Hurtip"` | `std::string` |
| Número | `24` ou `1.5` | `double` |
| Booleano | `true` | `bool` |
| Array | `[10, 20, 30]` | `std::shared_ptr<ArrayValue>` |

Os valores são armazenados utilizando `std::variant`.

```cpp
using RuntimeValue = std::variant<
    std::string,
    double,
    bool,
    std::shared_ptr<ArrayValue>
>;
```

Os arrays utilizam uma estrutura própria chamada `ArrayValue`, que armazena uma coleção de valores `RuntimeValue`.

Isso permite representar arrays com diferentes tipos de elementos e arrays aninhados.

Para mais detalhes, consulte [Arrays](../arrays.md).

## Representação numérica

O runtime utiliza `double` para representar números.

O Lexer reconhece números inteiros, decimais e em notação científica, como:

```hurtip
create integer = 10
create decimal = 1.5
create scientific = 1e+1
create large = 3.848192e+12
```

## Exibição de valores

A função nativa `view()` permite exibir valores no terminal.

```hurtip
view("Hello, Hurtip!")

create language = "Hurtip"
create version = 1

view(language)
view(version)
```

Também aceita múltiplos argumentos.

```hurtip
view("Language:", "Hurtip", "Version:", 1)
```

## Comentários

Comentários de linha podem ser escritos utilizando `//`.

```hurtip
// Este é um comentário

create age = 24 // Comentário na mesma linha

view(age)
```

Os comentários são ignorados durante a execução.

## Documentação relacionada

- [Arrays](../arrays.md)
- [Referência da linguagem](../language-reference.md)
- [Arquitetura](../architecture.md)
