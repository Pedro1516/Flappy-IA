<div align="center">

# 🐤 Flappy IA

**Um jogo inspirado em Flappy Bird para explorar redes neurais e algoritmos genéticos em C.**

[![Linguagem](https://img.shields.io/badge/Linguagem-C-A8B9CC?style=for-the-badge&logo=c&logoColor=white)](https://en.cppreference.com/w/c)
[![Raylib](https://img.shields.io/badge/Gr%C3%A1ficos-raylib-222222?style=for-the-badge&logo=raylib&logoColor=white)](https://www.raylib.com/)
![IA](https://img.shields.io/badge/IA-Neuroevolu%C3%A7%C3%A3o-7C3AED?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Em%20desenvolvimento-F59E0B?style=for-the-badge)

[Sobre](#-sobre-o-projeto) • [Arquitetura](#-arquitetura) • [Compilação](#-compilação-e-execução) • [Roadmap](#-roadmap)

</div>

---

## 📖 Sobre o projeto

O **Flappy IA** é um projeto experimental de inteligência artificial que combina um jogo 2D inspirado em Flappy Bird com a implementação de uma rede neural multicamadas (MLP) em C.

O objetivo é desenvolver agentes capazes de aprender a atravessar obstáculos autonomamente por meio da **neuroevolução**: em vez de ajustar os parâmetros da rede por backpropagation, uma população de agentes será submetida a seleção, cruzamento e mutação ao longo de sucessivas gerações.

A rede neural é implementada diretamente em C, sem frameworks de machine learning. A biblioteca **raylib** é utilizada para a interface gráfica, entrada do usuário e renderização do ambiente.

> [!NOTE]
> O projeto está em desenvolvimento. O modo manual e a estrutura básica da rede neural já estão presentes; o modo autônomo e o treinamento evolutivo ainda estão em implementação.

## ✨ Recursos

| Ambiente de simulação | Inteligência artificial |
| :--- | :--- |
| Física com gravidade e velocidade vertical | Estrutura de rede MLP com topologia configurável |
| Obstáculos com aberturas aleatórias | Inicialização aleatória de pesos e biases |
| Detecção de colisões | Alocação dinâmica de camadas e neurônios |
| Menu e reinício de partidas | Cinco funções de ativação disponíveis no código |
| Controle manual do pássaro | Estruturas de indivíduos e população |

## 🧠 Como a inteligência artificial deverá funcionar

A proposta é utilizar a rede neural como o controlador de cada pássaro. Os dados do ambiente são convertidos em entradas numéricas, processados pelas camadas da rede e transformados em uma decisão: **pular ou não pular**.

Exemplo de topologia planejada:

```mermaid
flowchart LR
    subgraph I[Entradas]
        direction TB
        A[Altura]
        B[Velocidade vertical]
        C[Distância do obstáculo]
        D[Limite superior]
        E[Limite inferior]
    end
    subgraph H[Camada oculta]
        direction TB
        N1((N1))
        N2((N2))
        N3((N3))
        N4((N4))
    end
    A & B & C & D & E --> N1 & N2 & N3 & N4
    N1 & N2 & N3 & N4 --> O((Saída))
    O --> P{Pular?}
```

*A topologia e as entradas acima são ilustrativas; a integração da rede com o jogo ainda será implementada.*

### 🧬 Ciclo de evolução genética

```mermaid
flowchart TD
    A[Inicializar população] --> B[Simular indivíduos]
    B --> C[Avaliar fitness]
    C --> D{Objetivo atingido?}
    D -->|Sim| E[Preservar melhor rede]
    D -->|Não| F[Selecionar pais]
    F --> G[Cruzamento]
    G --> H[Mutação]
    H --> I[Nova geração]
    I --> B
```

Cada indivíduo terá seus próprios pesos e biases. A evolução deverá favorecer as redes que sobreviverem por mais tempo e atravessarem mais obstáculos, permitindo que soluções melhores sejam descobertas ao longo das gerações.

### Funções de ativação

| Função | Expressão | Intervalo de saída |
| :--- | :--- | :--- |
| Sigmoid | $1/(1+e^{-x})$ | $(0,1)$ |
| ReLU | $\max(0,x)$ | $[0,+\infty)$ |
| Tanh | $\tanh(x)$ | $(-1,1)$ |
| Leaky ReLU | $\max(0.01x,x)$ | $\mathbb{R}$ |
| Linear | $x$ | $\mathbb{R}$ |

As expressões representam as definições matemáticas pretendidas. 

## 🏗️ Arquitetura

A implementação utiliza structs e ponteiros para organizar a memória da rede neural e preparar o gerenciamento da população.

```text
Population
└── Individual[]
    ├── fitness
    └── Network
        └── Layer[]
            └── Neuron[]
                ├── weights[]
                ├── bias
                ├── output
                └── activation
```

As camadas e os neurônios de cada camada são armazenados em vetores de structs, enquanto os pesos são alocados dinamicamente. Essa organização facilita o acesso aos parâmetros durante o processamento e as futuras operações genéticas.

### Estrutura do repositório

```text
Flappy-IA/
├── main.c       # Jogo, física, interface e colisões
├── neural.c     # Implementação da rede neural
├── neural.h     # Structs, enums e interface do módulo neural
├── main         # Executável presente no repositório
├── .gitignore
└── README.md
```

## 🚀 Compilação e execução

### Pré-requisitos

- GCC ou compilador C compatível;
- [Git](https://git-scm.com/);
- [raylib](https://github.com/raysan5/raylib), instalada e disponível para o compilador;
- Ambiente Linux ou WSL com suporte a janelas gráficas.

### 1. Clonar o repositório

```bash
git clone https://github.com/Pedro1516/Flappy-IA.git
cd Flappy-IA
```

### 2. Compilar

No Linux ou WSL, com raylib e suas dependências já instaladas:

```bash
gcc main.c neural.c -o main -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

Caso precise instalar a raylib, consulte o [guia oficial para GNU/Linux](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux).

### 3. Executar

```bash
./main
```

### 🎮 Controles

| Controle | Ação |
| :---: | :--- |
| Clique em **Play** | Iniciar partida manual |
| `SPACE` | Pular |
| `ENTER` | Reiniciar após Game Over |
| `ESC` | Fechar a janela |

O botão **Play IA** é reservado para o futuro modo autônomo.

## 🗺️ Roadmap

### Ambiente e rede neural

- [x] Ambiente 2D e modo manual
- [x] Gravidade, movimento e colisões
- [x] Estruturas de neurônios, camadas e rede
- [x] Inicialização e liberação de memória da rede
- [x] Estruturas de indivíduos e população
- [ ] Revisar a implementação das funções de ativação
- [ ] Implementar feedforward da rede neural
- [ ] Integrar as entradas do ambiente e a decisão de salto

### Neuroevolução

- [ ] Inicialização e liberação da população
- [ ] Simulação simultânea de múltiplos indivíduos
- [ ] Função de fitness
- [ ] Seleção de indivíduos
- [ ] Crossing over e mutação
- [ ] Elitismo e controle de gerações
- [ ] Modo de jogo autônomo

### Possíveis melhorias futuras

- [ ] Visualização da rede neural em tempo real
- [ ] Estatísticas e gráficos de evolução
- [ ] Salvamento e carregamento dos melhores genomas
- [ ] Configuração interativa da arquitetura e dos parâmetros genéticos
- [ ] Otimização e paralelização das simulações

## 🛠️ Tecnologias

| Tecnologia | Finalidade |
| :--- | :--- |
| **C** | Implementação do jogo e dos algoritmos de IA |
| **raylib** | Renderização 2D, interface e eventos |
| **MLP** | Arquitetura da rede neural |
| **Algoritmos genéticos** | Estratégia de treinamento planejada |
| **GCC** | Compilação |

## 🤝 Contribuições

Sugestões, correções e ideias para melhorar a simulação e o algoritmo de evolução são bem-vindas. Utilize as [Issues](https://github.com/Pedro1516/Flappy-IA/issues) para discutir melhorias ou reportar problemas.

## 👨‍💻 Autor

Desenvolvido por **[Pedro1516](https://github.com/Pedro1516)** como um projeto de exploração prática de programação em C, redes neurais e computação evolutiva.

---

<div align="center">

**Cada geração, uma nova oportunidade de aprender a voar.**

[![GitHub Stars](https://img.shields.io/github/stars/Pedro1516/Flappy-IA?style=social)](https://github.com/Pedro1516/Flappy-IA)

</div>
