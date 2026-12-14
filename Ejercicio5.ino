using System;

class DataCenterMonitor
{
    const int FILAS = 10;
    const int COLUMNAS = 10;

    static void Main()
    {
        int[,] cpu = new int[FILAS, COLUMNAS];

        // 1. Carga y validacion
        Console.WriteLine("--- CARGA DE SERVIDORES (0 a 100%) ---");
        for (int i = 0; i < FILAS; i++)
        {
            for (int j = 0; j < COLUMNAS; j++)
            {
                int valor;
                bool valido;
                do
                {
                    Console.Write($"Carga CPU [{i},{j}] (0-100): ");
                    valido = int.TryParse(Console.ReadLine(), out valor) && valor >= 0 && valor <= 100;
                    if (!valido) Console.WriteLine("Valor fuera de rango. Reingrese entre 0 y 100.");
                } while (!valido);
                cpu[i, j] = valor;
            }
        }

        // 2. Zonas criticas (> 85%) y fila con mayor promedio
        Console.WriteLine("\n--- ZONAS CRITICAS (CPU > 85%) ---");
        for (int i = 0; i < FILAS; i++)
            for (int j = 0; j < COLUMNAS; j++)
                if (cpu[i, j] > 85)
                    Console.WriteLine($"Servidor critico en Fila {i}, Columna {j} ({cpu[i, j]}%)");

        int filaMayorProm = 0;
        double mayorProm = -1;
        for (int i = 0; i < FILAS; i++)
        {
            double promFila = PromedioFila(cpu, i);
            if (promFila > mayorProm)
            {
                mayorProm = promFila;
                filaMayorProm = i;
            }
        }
        Console.WriteLine($"Fila con mayor promedio de carga: Fila {filaMayorProm} ({mayorProm:F2}%) -> Sugerencia: ventilacion extra.");

        // 3. Load Balancing
        int minCarga = cpu[0, 0];
        int maxCarga = cpu[0, 0];
        for (int i = 0; i < FILAS; i++)
        {
            for (int j = 0; j < COLUMNAS; j++)
            {
                if (cpu[i, j] < minCarga) minCarga = cpu[i, j];
                if (cpu[i, j] > maxCarga) maxCarga = cpu[i, j];
            }
        }
        int diferencia = maxCarga - minCarga;
        Console.WriteLine($"\n--- LOAD BALANCING ---");
        Console.WriteLine($"Minima: {minCarga}% | Maxima: {maxCarga}% | Diferencia: {diferencia}%");
        if (diferencia > 50)
            Console.WriteLine("ALERTA: Desbalanceo del Cluster.");

        // 4. Simulacion de fallo de fila
        Console.WriteLine("\n--- SIMULACION DE FALLO DE FILA ---");
        double promedioAntes = PromedioGeneral(cpu);
        Console.Write("Ingrese numero de fila a apagar (0-9): ");
        if (int.TryParse(Console.ReadLine(), out int filaApagon) && filaApagon >= 0 && filaApagon < FILAS)
        {
            for (int j = 0; j < COLUMNAS; j++)
                cpu[filaApagon, j] = 0;

            double promedioDespues = PromedioGeneral(cpu);
            Console.WriteLine($"Promedio antes: {promedioAntes:F2}% | Promedio despues: {promedioDespues:F2}%");
            Console.WriteLine($"Baja del promedio total: {(promedioAntes - promedioDespues):F2} puntos porcentuales.");
        }

        // 5. Mapa binario
        Console.WriteLine("\n--- MAPA BINARIO ([.] <20%, [#] 20-80%, [!] >80%) ---");
        for (int i = 0; i < FILAS; i++)
        {
            for (int j = 0; j < COLUMNAS; j++)
            {
                string simbolo;
                if (cpu[i, j] < 20) simbolo = "[.]";
                else if (cpu[i, j] <= 80) simbolo = "[#]";
                else simbolo = "[!]";
                Console.Write(simbolo + " ");
            }
            Console.WriteLine();
        }

        // 6. Consumo energetico estimado
        long consumoTotalWatts = 0;
        for (int i = 0; i < FILAS; i++)
            for (int j = 0; j < COLUMNAS; j++)
                consumoTotalWatts += 100 + (2 * cpu[i, j]);

        Console.WriteLine($"\nConsumo energetico total estimado: {consumoTotalWatts} W");
    }

    static double PromedioFila(int[,] cpu, int fila)
    {
        int suma = 0;
        for (int j = 0; j < COLUMNAS; j++) suma += cpu[fila, j];
        return (double)suma / COLUMNAS;
    }

    static double PromedioGeneral(int[,] cpu)
    {
        int suma = 0;
        for (int i = 0; i < FILAS; i++)
            for (int j = 0; j < COLUMNAS; j++)
                suma += cpu[i, j];
        return (double)suma / (FILAS * COLUMNAS);
    }
}
