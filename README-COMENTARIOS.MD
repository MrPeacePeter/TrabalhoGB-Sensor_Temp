# Estrutura do projeto
- Foi dividido em bibliotecas distintas: Wifi, MQTT e Sensor MAX6675
- Foram feitas aplicações Python para o desenvolvendo de um dashboard web via flask
- Foi criado um servidor em Docker timescaledb 

## Sobre a aplicação python
Foi criado em um arquivo protótipo via GEMINI.md utilizando o seguinte prompt...

### PYTHON & HTML

### Website - Dashboard
- Desenvolver um página simples em python e html.
- A página deve conter um gráfico ( Y - Temperatura, X - Tempo).
- A página deve conter semáforo, fora e na parte inferior gráfico e no centro, que mostra quando a temperatura chegar em 80 Graus Celsus, indicado em verde e em vermelho quando estiver sendo aquecido.
- O design da página pode ser minimalista.
- O python vai puxar as informações de um banco de dados Timescaledb/PostgresSQL
- No python que lê as informações do banco de dados e envia para o site, quando ler uma valor de 80 graus celsus, liga o semaforo verde e desliga o semaforo vermelho.
- Após que chegar em 80 graus celsus, ele espera 10 segundos e deleta a base inteira de dados e reinicia o processo, até que chegue nos 80 graus celsus novamente.

#### Visualização do gráfico
- Eixo Y: Mostra as temperatura em valores inteiros (10, 20, 30, 40, ...) em °C.
- Eixo X: Parte de 0s e vai incrementando (1s, 2s, 3s, ...), até que o a temperatura chegue em 80°C e o gráfico para de ler.

#### Informações do banco de dados
- Host: localhost
- Port: 5434
- User: postgres
- Password: postgres
- Database: postgres

#### Tabela do banco de dados
- Nome da tabela: Temp.
- Está em uma estrutura: Day (DD-MM-YYYY), Time (HH24:MM:SS), temperature.