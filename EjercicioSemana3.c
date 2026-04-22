#include <stdio.h>
#include <string.h>

int main (int argc, char *argv[]) {

    int opc, opc2;
    char alumnos[5][20];
    int contAlumnos = 0;
    char asignaturas[3][20] = {"Matematicas", "Fisica", "Quimica"};
    float cal[5][3][3] = {0.0};
    float prom[5][3] = {0};
    float promtotal[5] = {0};
    int haynotas = 0;

    int aprobados = 0;
    char malu[20], masig[20];
    char balu[20], basig[20];
    float nota, nota2;

    do {
        printf("\n---------------------Menú---------------------\n");
        printf("Seleccione una opción.\n");
        printf("1. Registrar estudiante.\n");
        printf("2. Ingresar notas.\n");
        printf("3. Ver promedios.\n");
        printf("4. Calificación más alta y más baja.\n");
        printf("5. Estudiantes aprobados.\n");
        printf("6. Salir.\n");
        printf(">> ");
        scanf("%d",&opc);

        switch (opc)
        {
        case 1:

            if (contAlumnos < 5)
            {
                printf("Ingrese el nombre del estudiante %d: ", contAlumnos+1);
                getchar(); // limpiar buffer
                fgets(alumnos[contAlumnos],20,stdin);
                alumnos[contAlumnos][strcspn(alumnos[contAlumnos], "\n")] = '\0'; // quitar salto de línea
                contAlumnos++;
            } else {
                printf("Ingreso máximo de 5 alumnos.\n");
            }

            break;

        case 2:

            if (contAlumnos == 0)
            {
                printf("No se ha ingresado ningun alumno.\n");
                break;
            }

            printf("Escoja el alumno del cual desea ingresar las notas:\n");
            for (int i = 0; i < contAlumnos; i++)
            {
                printf("%d. %s\n", i+1, alumnos[i]);
            }

            scanf("%d",&opc2);

            if (opc2 < 1 || opc2 > contAlumnos)
            {
                printf("Selección invalida.\n");
                break;
            }

            opc2--;

            // reiniciar promedios antes de recalcular
            promtotal[opc2] = 0;
            for (int j = 0; j < 3; j++) {
                prom[opc2][j] = 0;
            }

            for (int j = 0; j < 3; j++)
            {
                for (int k = 0; k < 3; k++)
                {
                    printf("\nIngrese la nota %d de la asignatura %s: ", k+1, asignaturas[j]);

                    do {
                        scanf("%f",&cal[opc2][j][k]);

                        if (cal[opc2][j][k] < 0 || cal[opc2][j][k] > 10)
                        {
                            printf("Ingreso invalido, intente nuevamente.\n>> ");
                        }

                    } while (cal[opc2][j][k] < 0 || cal[opc2][j][k] > 10);

                    prom[opc2][j] += cal[opc2][j][k];
                    promtotal[opc2] += cal[opc2][j][k];
                }

                prom[opc2][j] /= 3;
            }

            promtotal[opc2] /= 9;
            haynotas = 1;

            break;

        case 3:

            if (haynotas == 0)
            {
                printf("No se ha ingresado ninguna nota.\n");
                break;
            }

            printf("\n-------------------Promedios-------------------\n");
            printf("Nombres\tMatematicas\tFisica\tQuimica\n");

            for (int i = 0; i < contAlumnos; i++)
            {
                printf("%s\t%.2f\t\t%.2f\t%.2f\n",
                       alumnos[i], prom[i][0], prom[i][1], prom[i][2]);
            }

            break;

        case 4:

            if (contAlumnos == 0 || haynotas == 0)
            {
                printf("No hay datos suficientes.\n");
                break;
            }

            nota = -1;
            nota2 = 11;

            // nota más alta
            for (int i = 0; i < contAlumnos; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    for (int k = 0; k < 3; k++)
                    {
                        if (nota < cal[i][j][k])
                        {
                            nota = cal[i][j][k];
                            strcpy(malu, alumnos[i]);
                            strcpy(masig, asignaturas[j]);
                        }
                    }
                }
            }

            printf("La nota más alta es del alumno %s en %s: %.2f\n",
                   malu, masig, nota);

            // nota más baja
            for (int i = 0; i < contAlumnos; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    for (int k = 0; k < 3; k++)
                    {
                        if (nota2 > cal[i][j][k])
                        {
                            nota2 = cal[i][j][k];
                            strcpy(balu, alumnos[i]);
                            strcpy(basig, asignaturas[j]);
                        }
                    }
                }
            }

            printf("La nota más baja es del alumno %s en %s: %.2f\n",
                   balu, basig, nota2);

            break;

        case 5:

            if (haynotas == 0)
            {
                printf("No hay notas registradas.\n");
                break;
            }

            printf("Aprobados:\n");
            for (int i = 0; i < contAlumnos; i++)
            {
                if (promtotal[i] >= 6)
                {
                    printf("%s\n", alumnos[i]);
                }
            }

            printf("Reprobados:\n");
            for (int i = 0; i < contAlumnos; i++)
            {
                if (promtotal[i] < 6)
                {
                    printf("%s\n", alumnos[i]);
                }
            }

            break;

        case 6:
            printf("Hasta la proxima...\n");
            break;

        default:
            printf("Opción inválida.\n");
            break;
        }

    } while (opc != 6);

    return 0;
}