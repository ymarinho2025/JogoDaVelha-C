- Alternância automática de turnos (X e O)
- Validação de coordenadas inseridas
- Verificação de posição já ocupada
- Detecção de vitória por:
  - Linhas
  - Colunas
  - Diagonal principal
  - Diagonal secundária
- Detecção de empate (velha)
- Opção de reiniciar o jogo

---

## 🧠 Estrutura do Código

O projeto está organizado em funções, cada uma responsável por uma parte específica da lógica:

### 🔹 Inicialização

```c
void inicializarMatriz()