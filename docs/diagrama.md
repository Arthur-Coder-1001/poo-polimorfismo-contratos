# Modelo de classes

`Sensor` é a classe abstrata que define o contrato. Operações marcadas com `*` são abstratas (virtuais puras em C++, `@abstractmethod` em Python). O painel depende só de `Sensor`: recebe uma referência e não possui os sensores (linha tracejada = dependência, não composição). Quem cria os sensores concretos é `main`.

```mermaid
classDiagram
    direction TB

    class Sensor {
        <<abstract>>
        -tag_ : string
        #Sensor(tag : string)
        +tag() string
        +valor()* double
        +unidade()* string
        +atualizar(leitura : double)* bool
        +emAlerta()* bool
    }

    class SensorNivel {
        -valor_ : double
        +valor() double
        +unidade() string
        +atualizar(leitura : double) bool
        +emAlerta() bool
    }

    class SensorTemperatura {
        -valor_ : double
        +valor() double
        +unidade() string
        +atualizar(leitura : double) bool
        +emAlerta() bool
    }

    class SensorPressao {
        -valor_ : double
        +valor() double
        +unidade() string
        +atualizar(leitura : double) bool
        +emAlerta() bool
    }

    class Painel {
        <<módulo>>
        +linhaPainel(sensor : const Sensor&) string
    }

    class main {
        <<programa>>
    }

    Sensor <|-- SensorNivel
    Sensor <|-- SensorTemperatura
    Sensor <|-- SensorPressao
    Painel ..> Sensor : consulta por referência
    main ..> SensorNivel : cria
    main ..> SensorTemperatura : cria
    main ..> SensorPressao : cria
    main ..> Painel : chama
```

| Especialização | Inicial | Faixa aceita | Unidade | Alerta |
|---|---:|---|---|---|
| `SensorNivel` | 50 | 0..100 | % | valor < 20 |
| `SensorTemperatura` | 25 | -40..125 | C | valor > 45 |
| `SensorPressao` | 1 | 0..10 | bar | valor > 8 |

Em Python, os nomes seguem a convenção da linguagem (`em_alerta()`, `linha_painel()`, `tag` como propriedade); a estrutura é a mesma.

## Por que a pressão não exigiu mudar o painel

O painel só conhece o contrato `Sensor` e chama `valor()`, `unidade()` e `emAlerta()` através dele. A regra de cada sensor (faixa, unidade, alerta) fica dentro da própria especialização, e a chamada virtual escolhe em tempo de execução qual implementação roda. Por isso, acrescentar `SensorPressao` foi só criar mais uma implementação do mesmo contrato: `src/painel.cpp` e `src/painel.py` ficaram iguais aos da etapa 01, e o painel já formata `PT-301: 8.5 bar | ALERTA`. O painel está aberto a novos tipos de sensor e fechado para modificação.
