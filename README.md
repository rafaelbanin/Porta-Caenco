# Projeto Porta do CanecoLabs

Este projeto implementa um sistema de controle de acesso para a porta do Departamento de Computação da Universidade de São Carlos. O sistema utiliza um microcontrolador ESP32, um leitor de RFID, um teclado matricial e um display LCD. A comunicação com um servidor Python permite a autenticação, o gerenciamento de usuários e o agendamento de horários.

## Visão Geral

O sistema foi projetado para controlar o acesso à porta, permitindo que usuários autorizados a abram utilizando um cartão RFID. Além disso, o sistema oferece funcionalidades como cadastro de novos usuários, agendamento de horários de acesso e uma senha de emergência para abertura manual.

## Funcionalidades

* **Abertura por RFID:** Usuários cadastrados podem aproximar seus cartões RFID para destravar a porta. O sistema verifica no servidor se o acesso é permitido e, em caso afirmativo, aciona o motor.
* **Agendamento de Horário:** Usuários podem agendar um dia e hora específicos para acessar o local.
* **Cadastro de Usuários:** Um novo usuário pode ser cadastrado no sistema. O processo exige a leitura de um novo cartão RFID, a inserção de informações como nome e RA através do teclado, e a autorização final de um administrador com seu próprio cartão.
* **Verificação de Cadastro:** Permite verificar se um cartão RFID já está cadastrado no banco de dados.
* **Consulta de Horários:** Usuários podem consultar os horários já agendados para um determinado dia.
* **Senha de Emergência:** Uma combinação secreta no teclado ativa um modo que permite a abertura da porta com uma senha numérica.
* **Interface com Display LCD:** Um display LCD 16x2 fornece feedback ao usuário, exibindo o menu de opções, instruções e mensagens de status.
* **Gerenciamento via Servidor:** Um servidor em Python, conectado a um banco de dados MySQL, gerencia todas as operações de usuários, horários e histórico de acesso.
* **Controle do Motor da Porta:** O sistema controla um motor para travar e destravar a porta. O sistema também pode fechar a porta automaticamente se ela permanecer aberta por muito tempo.

## Componentes de Hardware

* **Microcontrolador:** ESP32
* **Leitor RFID:** MFRC522
* **Display:** LiquidCrystal I2C 16x2
* **Teclado:** Teclado matricial 4x3
* **Driver do Motor:** Controlado pelos pinos IN1, IN2 e ENABLE_PIN
* **Motor:** Motor para o mecanismo da fechadura da porta
* **Switch do Motor:** Para a verificação se a porta se encontra fechada ou não há um switch dentro dos mecanismos de destravamento da porta.

## Arquitetura do Software

O sistema é dividido em duas partes principais: o firmware embarcado no ESP32 e o script do servidor.

### Firmware (C++/Arduino)

O código do ESP32 (`door.ino` e arquivos auxiliares) é responsável por:
* Inicializar e gerenciar os periféricos (LCD, RFID, Teclado).
* Exibir o menu de opções e interagir com o usuário.
* Ler os dados do teclado e do leitor RFID.
* Enviar comandos formatados para o servidor via comunicação serial.
* Receber e interpretar as respostas do servidor para tomar ações (como abrir a porta).
* Controlar diretamente o motor da porta.

**Funções do Menu:**
* **'1' Abrir Porta (`abrirPorta`):** Solicita a leitura do cartão e envia um comando "ACESSO" ao servidor. Se autorizado, aciona o motor.
* **'2' Marcar Horário (`marcarHorario`):** Pede ao usuário para inserir um dia e uma hora, lê o cartão RFID e envia o comando "MARCAR" ao servidor.
* **'3' Checar Cadastro (`checarCadastro`):** Solicita a leitura do cartão e envia o comando "CHECAR_CADASTRO" para o servidor.
* **'4' Criar Cadastro (`criarCadastro`):** Guia o usuário pelo processo de inserção de dados e autorização, enviando os comandos "AUTORIZADO" e "ADICIONAR" ao servidor.
* **'5' Checar Horário (`checarHorario`):** Pergunta o dia e envia uma solicitação ao servidor para obter os horários agendados.
* **'9' + '5' + '7' Acesso de Emergência (`pedirSenha`):** Sequência secreta que ativa a tela de inserção de senha.

### Servidor (Python)

O script `server.py` é responsável por:
* Estabelecer a comunicação serial com o ESP32.
* Conectar-se a um banco de dados MySQL (`porta`).
* Processar os comandos recebidos do ESP32.
* Executar operações no banco de dados, como inserir, deletar, e consultar usuários e horários.
* Enviar respostas de "OK" ou "ERRO" de volta para o ESP32.

### Database do MySQL
O banco de dados tem como nome 'porta' e nele é possível encontrar 3 tabelas:
* **usuarios:** É guardado as informações do usuário cadastrado, sendo eles o rfid, nome, RA e autorizado(se é admnistrador ou não).
* **horarios:** Guarda os horários marcados pelos usuários, sendo as informações armazenadas nessa tabela o rfid_usuario, dia, hora_inicio.
* **historico:** Armazena um log de entrada do laboratório por motivos de segurança

**Comandos do Servidor:**
* `ADICIONAR`: Adiciona ou atualiza um usuário no banco de dados.
* `BUSCAR`: Retorna os dados de um usuário a partir do RFID.
* `REMOVER`: Remove um usuário e seus horários agendados.
* `MARCAR`: Agenda um novo horário para um usuário, validando conflitos.
* `ACESSO`: Verifica se um usuário pode entrar no horário atual e registra a entrada no histórico.
* `LISTAR`: Retorna a lista de todos os usuários cadastrados.
* `CHECAR_HORARIO`: Retorna os horários agendados para um dia específico.
* `AUTORIZADO`: Verifica se um RFID pertence a um usuário com permissões de administrador.
* `CHECAR_CADASTRO`: Verifica se um RFID está presente no banco de dados.

## Instalação e Configuração

### Pré-requisitos

**Hardware:**
* Os componentes de hardware listados acima.
* Conexões de fiação de acordo com os pinos definidos nos arquivos de código (`door.ino` e `motor.cpp`).

**Software:**
* **Arduino IDE** ou **PlatformIO** para compilar e carregar o firmware no ESP32.
* **Python 3.x**.
* **Bibliotecas Python:** `pyserial`, `mysql-connector-python`.
* **Servidor de Banco de Dados MySQL**.

### Configuração do Banco de Dados

1.  Crie um banco de dados no MySQL chamado `porta`.
2.  Crie as tabelas necessárias: `usuarios`, `horarios`, e `historico`.
3.  Crie um usuário no MySQL com as credenciais especificadas na função `get_db()` do `server.py`.

### Configuração do Servidor

1.  Instale as bibliotecas Python necessárias:
    ```bash
    pip install pyserial mysql-connector-python
    ```
2.  Atualize a porta serial (`/dev/ttyACM0`) no `server.py` para corresponder à porta onde o ESP32 está conectado.
3.  Execute o servidor:
    ```bash
    python server.py
    ```

### Configuração do Firmware

1.  Abra o projeto `door.ino` na sua IDE de preferência.
2.  Instale as bibliotecas Arduino necessárias: `Keypad`, `LiquidCrystal_I2C`, `MFRC522`.
3.  Verifique se os pinos definidos para o teclado, LCD, e leitor RFID correspondem à sua montagem física.
4.  Compile e carregue o firmware para o ESP32.

## Uso

1.  Após ligar o sistema, o LCD exibirá uma tela de boas-vindas e, em seguida, o menu principal.
2.  O LCD desligará após 30 segundos de inatividade. Pressione qualquer tecla para reativá-lo.
3.  Use o teclado numérico para selecionar uma das opções do menu.
4.  Siga as instruções exibidas no LCD para cada operação. A tecla `#` geralmente é usada para confirmar e `*` para apagar o último caractere.