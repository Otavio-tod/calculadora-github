#include <stdio.h>
#include <math.h>

float soma(float a, float b) // função de soma
{
    float soma_valor = a + b;
    return soma_valor;
}

float subtracao(float a, float b) // função de subtração
{
    float sub_valor = a - b;
    return sub_valor;
}

float multiplicar(float a, float b) // função de multiplicação
{
    float mult_valor = a * b;
    return mult_valor;
}
float dividir(float a, float b) // função de divisão
{
    float div_valor = (float)a / b;
    return div_valor;
}
float potencia(float base, int expoente)
{
    float resultado = 1;
    int expoente_negativo = 0;
    if (expoente < 0)
    {
        expoente = expoente * -1;
        expoente_negativo = 1;
    }
    for (int i = 1; i <= expoente; i++)
    {
        resultado = resultado * base;
    }
    if (expoente_negativo == 1)
    {
        resultado = 1 / resultado;
    }
    return resultado;
}

void ler_numero(float *destino)
{
    while (scanf("%f", destino) != 1)
    {
        printf("\n[ERRO] Entrada invalida! Digite apenas numeros.\n");
        while (getchar() != '\n')
            ;
        printf("Tente de novo: ");
    }
}

void ler_dois_numeros(float *a, float *b)
{
    printf("Digite o primeiro numero: ");
    ler_numero(a);
    printf("Digite o segundo numero: ");
    ler_numero(b);
}

float historico[10];
int total_operacoes = 0;

int main(void)
{
    int opcao = 0;

    while (opcao != 8)
    {
        float resultado_geral = 0;
        int deu_certo = 1;

        printf("1 - Soma\n");
        printf("2 - Subtracao\n");
        printf("3 - Multiplicacao\n");
        printf("4 - Divisao\n");
        printf("5 - Raiz Quadrada\n");
        printf("6 - Potencia\n");
        printf("7 - Historico\n");
        printf("8 - Sair\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1)
        {
            printf("\n[ERRO] Entrada invalida! Digite apenas numeros.\n");
            while (getchar() != '\n')
                ;

            opcao = 0;
            continue;
        }

        if (opcao != 8)
        {
            if (opcao < 1 || opcao > 7)
            {
                printf("\n[ERRO] Opcao invalida!\n");
            }
            if (opcao == 1)
            {
                float num1, num2;
                ler_dois_numeros(&num1, &num2);
                // soma
                resultado_geral = soma(num1, num2);
                printf("Resultado: %.2f\n", resultado_geral);
            }
            else if (opcao == 2)
            {
                float num1, num2;
                ler_dois_numeros(&num1, &num2);
                resultado_geral = subtracao(num1, num2);
                printf("Resultado: %.2f\n", resultado_geral);
            }
            else if (opcao == 3)
            {
                float num1, num2;
                ler_dois_numeros(&num1, &num2);
                resultado_geral = multiplicar(num1, num2);
                printf("Resultado: %.2f\n", resultado_geral);
            }
            else if (opcao == 4)
            {
                float num1, num2;
                ler_dois_numeros(&num1, &num2);
                if (num2 == 0)
                {
                    deu_certo = 0;
                    printf("\nERRO, NAO E POSSIVEL DIVIDIR POR 0\n");
                }
                else
                {
                    resultado_geral = dividir(num1, num2);
                    printf("Resultado: %.2f\n", resultado_geral);
                }
            }
            else if (opcao == 5)
            {
                float num1;
                printf("Digite o numero: ");
                ler_numero(&num1);
                if (num1 < 0)
                {
                    deu_certo = 0;
                    printf("\nERRO, NAO EXISTE RAIZ QUADRADA REAL DE NUMERO NEGATIVO\n");
                }
                else
                {
                    resultado_geral = sqrt(num1);
                    printf("Resultado: %.2f\n", resultado_geral);
                }
            }
            else if (opcao == 6)
            {
                float num1, num2;
                ler_dois_numeros(&num1, &num2);
                resultado_geral = potencia(num1, num2);
                printf("Resultado: %.2f\n", resultado_geral);
            }
            // --- 1\. SALVAR NO HISTÓRICO (Operações 1 a 6) ---
            if (opcao >= 1 && opcao <= 6 && deu_certo == 1)
            {
                if (total_operacoes < 10)
                {
                    historico[total_operacoes] = resultado_geral;
                    total_operacoes++;
                }
                else
                {
                    for (int i = 0; i <= 8; i++)
                    {
                        historico[i] = historico[i + 1];
                    }
                    historico[9] = resultado_geral;
                }
            }
            // --- 2\. EXIBIR O HISTÓRICO (Opção 7) ---
            else if (opcao == 7)
            {
                printf("\n=== HISTORICO DE RESULTADOS ===\n");
                if (total_operacoes == 0)
                {
                    printf("Nenhum resultado registrado ainda.\n");
                }
                else
                {
                    for (int i = 0; i < total_operacoes; i++)
                    {
                        printf("%d. Resultado: %.2f\n", i + 1, historico[i]);
                    }
                }
                printf("===============================\n");
            }
        }
    }

    printf("Saindo...\n");
    return 0;
}
