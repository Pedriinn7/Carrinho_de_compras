# Carrinho de Compras

Trabalho LP1 · Pedro Victor Façanha dos Santos

Sistema de carrinho de compras em C++ que demonstra herança, polimorfismo e interfaces. Há dois tipos de carrinho: o **comum**, com limite de unidades e sem desconto, e o **premium**, sem limite e com desconto percentual. A interação é feita por menu no terminal, e o estado é persistido em `carrinhos.txt`.

## Arquitetura

| Arquivo | Responsabilidade |
|---|---|
| `IOperacoesCarrinho.h` | Interface com as operações de carrinho (métodos puramente virtuais) |
| `IDesconto.h` | Interface de desconto (`aplicarDesconto`) |
| `Carrinho.h/.cpp` | Classe abstrata base: estado, validação, histórico e operações comuns |
| `CarrinhoComum.h/.cpp` | Carrinho com limite de unidades; sem desconto |
| `CarrinhoPremium.h/.cpp` | Carrinho sem limite; implementa `IDesconto` |
| `Entrada.h/.cpp` | Leitura e validação da entrada do usuário |
| `Sistema.h/.cpp` | Menu, operações de alto nível e persistência |
| `Util.h/.cpp` | Moeda, arredondamento em centavos, comparação textual e limite de históricos |
| `main.cpp` | Ponto de entrada |

```
<<interface>> IOperacoesCarrinho        <<interface>> IDesconto
+ adicionarItem(nome, preco, qtd): bool + aplicarDesconto(): void
+ removerItem(nome): bool
+ consultarTotal() const: double
+ exibirCarrinho() const: void

Carrinho (abstrata) --realiza--> IOperacoesCarrinho
  + adicionarItem() {abstract}

CarrinhoComum    --herda--> Carrinho
CarrinhoPremium  --herda--> Carrinho
                 --realiza--> IDesconto
```

`Sistema` mantém um `vector<unique_ptr<Carrinho>>` e trata todos os carrinhos pela base, então o menu não conhece os tipos concretos. As regras de adição seguem o padrão *template method*: `Carrinho::adicionarItem` faz a validação comum e consulta o gancho `aceitaQuantidade`, que cada subclasse sobrescreve.

## Regras de negócio

- **Limite do comum** conta unidades. Adicionar um produto já presente soma à quantidade e também respeita o limite.
- **Desconto (premium):** taxa em percentual, de 0,01% a 50%. Aplicado uma única vez, vale para itens adicionados depois, é cancelado se o carrinho ficar vazio e é recusado se arredondar para zero.
- **Total** é armazenado já com o desconto. O subtotal é derivado de preços e quantidades.
- **Produto repetido** precisa ter o mesmo preço cadastrado; as quantidades são somadas.
- **Remoção** retira todas as unidades do produto.
- **Limites:** preço até R$ 1.000.000,00 por unidade; até 10.000 unidades por produto; até 1.000 produtos distintos por carrinho; limite do comum até 10.000 unidades.
- **Identificadores** (código, cliente, produto) são comparados sem diferenciar maiúsculas e acentos. Nomes precisam conter ao menos uma letra.
- **Valores numéricos** aceitam vírgula ou ponto decimal, com 1 a 2 casas, sem separador de milhar.
- **Enter vazio** cancela a operação em andamento.

## Erros e registro de operações

- As regras de negócio não imprimem nada. Cada operação grava a sua mensagem em `ultimaMensagem`, que o `Sistema` exibe.
- Erros de digitação são exibidos e registrados pela `Entrada`, no carrinho em andamento ou no histórico geral.
- Operações aceitas, recusadas, canceladas e consultas são registradas no histórico do carrinho e no `historicoGeral`, com o código do carrinho entre colchetes.
- Cada histórico guarda até `Util::MAX_REGISTROS` (1000) registros; ao exceder, o mais antigo é descartado.

## Persistência

O estado é gravado em `carrinhos.txt`, na pasta de execução, ao sair pelo menu (opção 0) ou quando a entrada termina. Na inicialização, o arquivo é lido se existir.

Formato: uma linha por registro, com campos separados por tabulação.

```
CARRINHO  <tipo> <codigo> <cliente> <parametro> <desconto: 0|1>
ITEM      <nome> <preco> <quantidade>
HIST      <registro do histórico do carrinho>
GERAL     <registro do histórico geral>
```

O `<parametro>` é o limite de itens (comum) ou a taxa de desconto (premium). Na carga:

- o total é recalculado, não lido do arquivo;
- os dados passam pelas mesmas validações dos construtores e dos métodos de adição;
- um item rejeitado pelas regras é ignorado; um carrinho inválido é descartado; ambos são contados e informados ao usuário;
- os históricos salvos substituem os registros gerados durante a recriação.

## Menu

| Opção | Operação |
|---|---|
| 1 | Cadastrar carrinho |
| 2 | Adicionar produto |
| 3 | Remover produto |
| 4 | Consultar total |
| 5 | Aplicar desconto (premium) |
| 6 | Exibir carrinho |
| 7 | Exibir histórico do carrinho |
| 8 | Listar carrinhos |
| 9 | Exibir histórico geral |
| 0 | Sair (salva os dados) |

## Elementos além do UML

| Elemento | Justificativa |
|---|---|
| `Entrada` | Centraliza a validação; as classes de negócio não dependem de `std::cin`. |
| `Sistema` | Separa o menu do `main` e mantém as regras de negócio sem entrada e saída. |
| `Util` | Funções compartilhadas. `centavos()` evita erros de ponto flutuante em valores monetários. |
| `dados` (preço e quantidade por item) | Permite recalcular o total ao remover um produto. |
| `ultimaMensagem` | Mantém as regras sem saída direta no terminal. |
| `historicoGeral` (ponteiro) | Registro único de todas as operações, consultado pela opção 9. |
| `descontoAplicado` | Impede aplicar o desconto mais de uma vez. |
| Constantes de limite | Evitam estouro nos cálculos e valores fora de escala. |
| `MAX_REGISTROS` | Limita o crescimento dos históricos em memória. |
| `const` em `consultarTotal` e `exibirCarrinho` | Explicita que não alteram o estado. |
| Getters, `buscarPreco`, `podeAdicionar`, `podeRemover` | Consultas sem efeito colateral. `podeAdicionar` e `podeRemover` verificam a operação antes de pedir os dados ao usuário. |
| `exibirHistorico()` | Exibe o histórico do carrinho (opção 7). |
| `registrarCancelamento`, `registrarRecusa` | Padronizam o registro de cancelamentos e recusas. |
| Ganchos protegidos (`aceitaQuantidade`, `calcularDesconto`, `aposRemover`) | Permitem que cada subclasse altere apenas a regra específica. |
| API de persistência (`restaurarItem`, `restaurarDesconto`, `restaurarHistorico`, leituras de itens) | Repõem o estado sem registrar novas operações. |
| Destrutores virtuais nas interfaces e em `Carrinho` | Permitem destruir objetos derivados por ponteiro da base. |
| Cópia proibida em `Carrinho` e `Sistema` | Carrinhos têm código único, e a entrada e os carrinhos guardam ponteiros e referências para o histórico. |
| Opções 6 a 9 do menu | Exibição, histórico e listagem, necessárias para conferir o estado e escolher um carrinho. |
| Persistência em `carrinhos.txt` | Preserva os carrinhos entre execuções. |

