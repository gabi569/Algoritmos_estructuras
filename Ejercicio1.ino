using System;
using System.Globalization;

class Ejercicio1CadenaFrio
{
    const int TOTAL_ENVIOS = 500;
    static readonly string[] ZONAS = { "Zona Norte", "Zona Sur", "Zona Este", "Zona Oeste" };

    static void Main()
    {
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        string[] ids = new string[TOTAL_ENVIOS];
        string[] tipos = new string[TOTAL_ENVIOS]; // "Vacuna", "Suero", "Insumo"
        double[] temperaturas = new double[TOTAL_ENVIOS];
        string[] destinos = new string[TOTAL_ENVIOS];
        double[] costos = new double[TOTAL_ENVIOS];
        string[] estados = new string[TOTAL_ENVIOS]; // "APTO" o "DESCARTADO"

        CargarEnvios(ids, tipos, temperaturas, destinos, costos, estados);

        bool salir = false;
        while (!salir)
        {
            Console.WriteLine("\n=== SISTEMA DE CADENA DE FRIO (500 ENVIOS) ===");
            Console.WriteLine("1. Analisis de perdidas y costos por zona");
            Console.WriteLine("2. Buscar paquete por ID");
            Console.WriteLine("3. Estadisticas de distribucion");
            Console.WriteLine("4. Reporte final de simulacion");
            Console.WriteLine("5. Salir");
            Console.Write("Seleccione una opcion: ");

            string opcion = Console.ReadLine()?.Trim() ?? "";
            switch (opcion)
            {
                case "1":
                    MostrarAnalisisPerdidas(destinos, costos, estados);
                    break;
                case "2":
                    BuscarPaquetePorId(ids, tipos, temperaturas, destinos, costos, estados);
                    break;
                case "3":
                    MostrarEstadisticas(ids, tipos, temperaturas, destinos, costos, estados);
                    break;
                case "4":
                    MostrarReporteFinal(costos, estados);
                    break;
                case "5":
                    salir = true;
                    break;
                default:
                    Console.WriteLine("Opcion no valida.");
                    break;
            }
        }
    }

    // 1. Carga de datos y 2. Validacion de cadena de frio
    static void CargarEnvios(
        string[] ids, string[] tipos, double[] temperaturas,
        string[] destinos, double[] costos, string[] estados)
    {
        Random rnd = new Random(42); // Semilla fija para reproducibilidad; usa new Random() para variar
        string[] tiposDisponibles = { "Vacuna", "Suero", "Insumo" };

        for (int i = 0; i < TOTAL_ENVIOS; i++)
        {
            ids[i] = $"PKG-{i + 1:D4}";
            tipos[i] = tiposDisponibles[rnd.Next(tiposDisponibles.Length)];
            destinos[i] = ZONAS[rnd.Next(ZONAS.Length)];
            costos[i] = Math.Round(rnd.NextDouble() * 4900 + 100, 2); // Entre 100 y 5000

            if (tipos[i] == "Vacuna")
                temperaturas[i] = Math.Round(rnd.NextDouble() * 12 - 1, 1); // -1.0 a 11.0 °C
            else if (tipos[i] == "Suero")
                temperaturas[i] = Math.Round(rnd.NextDouble() * 20 - 1, 1); // -1.0 a 19.0 °C
            else
                temperaturas[i] = Math.Round(rnd.NextDouble() * 18 + 15, 1); // 15.0 a 33.0 °C

            estados[i] = EvaluarEstado(tipos[i], temperaturas[i]);
        }

        Console.WriteLine($"Se cargaron y validaron {TOTAL_ENVIOS} envios correctamente.");
    }

    static string EvaluarEstado(string tipo, double temp)
    {
        if (tipo == "Vacuna")
            return (temp >= 2.0 && temp <= 8.0) ? "APTO" : "DESCARTADO";

        if (tipo == "Suero")
            return (temp >= 1.0 && temp <= 15.0) ? "APTO" : "DESCARTADO";

        // "Insumo" no requiere frio critico en esta regla
        return "APTO";
    }

    // 3. Analisis de perdidas y costos
    static void MostrarAnalisisPerdidas(string[] destinos, double[] costos, string[] estados)
    {
        double[] perdidasZona = new double[ZONAS.Length];
        int[] totalZona = new int[ZONAS.Length];
        int[] fallasZona = new int[ZONAS.Length];

        for (int i = 0; i < TOTAL_ENVIOS; i++)
        {
            int idxZona = Array.IndexOf(ZONAS, destinos[i]);
            if (idxZona >= 0)
            {
                totalZona[idxZona]++;
                if (estados[i] == "DESCARTADO")
                {
                    perdidasZona[idxZona] += costos[i];
                    fallasZona[idxZona]++;
                }
            }
        }

        Console.WriteLine("\n--- Perdidas y % de fallas por zona ---");
        int zonaMayorFalla = 0;
        double mayorPorcentaje = -1;

        for (int z = 0; z < ZONAS.Length; z++)
        {
            double pctFalla = totalZona[z] > 0 ? (fallasZona[z] * 100.0 / totalZona[z]) : 0.0;
            Console.WriteLine($"{ZONAS[z]}: Perdida = ${perdidasZona[z]:F2} | Fallas = {fallasZona[z]}/{totalZona[z]} ({pctFalla:F2}%)");

            if (pctFalla > mayorPorcentaje)
            {
                mayorPorcentaje = pctFalla;
                zonaMayorFalla = z;
            }
        }

        Console.WriteLine($"Zona con mayor porcentaje de fallas: {ZONAS[zonaMayorFalla]} ({mayorPorcentaje:F2}%)");
    }

    // 4. Busqueda e integridad
    static void BuscarPaquetePorId(
        string[] ids, string[] tipos, double[] temperaturas,
        string[] destinos, double[] costos, string[] estados)
    {
        Console.Write("Ingrese el ID del paquete (ej. PKG-0001): ");
        string buscado = (Console.ReadLine() ?? "").Trim().ToUpperInvariant();

        int idx = -1;
        for (int i = 0; i < TOTAL_ENVIOS; i++)
        {
            if (ids[i].Equals(buscado, StringComparison.OrdinalIgnoreCase))
            {
                idx = i;
                break;
            }
        }

        if (idx == -1)
        {
            Console.WriteLine("Paquete no encontrado.");
            return;
        }

        Console.WriteLine("\n--- Datos del paquete ---");
        Console.WriteLine($"ID:          {ids[idx]}");
        Console.WriteLine($"Tipo:        {tipos[idx]}");
        Console.WriteLine($"Temperatura: {temperaturas[idx]:F1} °C");
        Console.WriteLine($"Destino:     {destinos[idx]}");
        Console.WriteLine($"Costo:       ${costos[idx]:F2}");
        Console.WriteLine($"Estado:      {estados[idx]}");

        if (estados[idx] == "DESCARTADO")
        {
            double minPermitido = tipos[idx] == "Vacuna" ? 2.0 : 1.0;
            double maxPermitido = tipos[idx] == "Vacuna" ? 8.0 : 15.0;

            if (temperaturas[idx] > maxPermitido)
            {
                double diff = temperaturas[idx] - maxPermitido;
                Console.WriteLine($"Desvio:      {diff:F1} °C POR ENCIMA del limite maximo ({maxPermitido:F1} °C).");
            }
            else if (temperaturas[idx] < minPermitido)
            {
                double diff = minPermitido - temperaturas[idx];
                Console.WriteLine($"Desvio:      {diff:F1} °C POR DEBAJO del limite minimo ({minPermitido:F1} °C).");
            }
        }
    }

    // 5. Estadisticas de distribucion
    static void MostrarEstadisticas(
        string[] ids, string[] tipos, double[] temperaturas,
        string[] destinos, double[] costos, string[] estados)
    {
        double sumaTempSur = 0;
        int countSur = 0;

        string idMasCaroApto = "Ninguno";
        double mayorCostoApto = -1;

        int insumosSobre25 = 0;

        for (int i = 0; i < TOTAL_ENVIOS; i++)
        {
            if (destinos[i] == "Zona Sur")
            {
                sumaTempSur += temperaturas[i];
                countSur++;
            }

            if (estados[i] == "APTO" && costos[i] > mayorCostoApto)
            {
                mayorCostoApto = costos[i];
                idMasCaroApto = ids[i];
            }

            if (tipos[i] == "Insumo" && temperaturas[i] > 25.0)
            {
                insumosSobre25++;
            }
        }

        Console.WriteLine("\n--- Estadisticas de distribucion ---");
        if (countSur > 0)
            Console.WriteLine($"Promedio de temperatura en Zona Sur: {(sumaTempSur / countSur):F2} °C");
        else
            Console.WriteLine("No hubo envios hacia Zona Sur.");

        if (mayorCostoApto >= 0)
            Console.WriteLine($"Producto APTO mas caro: {idMasCaroApto} (${mayorCostoApto:F2})");
        else
            Console.WriteLine("No hay productos APTOS.");

        Console.WriteLine($"Insumos que superaron los 25 °C: {insumosSobre25}");
    }

    // 6. Simulacion de salida / Reporte final
    static void MostrarReporteFinal(double[] costos, string[] estados)
    {
        int aptos = 0;
        double montoAsegurado = 0;

        for (int i = 0; i < TOTAL_ENVIOS; i++)
        {
            if (estados[i] == "APTO")
            {
                aptos++;
                montoAsegurado += costos[i];
            }
        }

        double efectividad = (aptos * 100.0) / TOTAL_ENVIOS;

        Console.WriteLine("\n=== REPORTE FINAL DE INTEGRIDAD ===");
        Console.WriteLine($"Total de envios procesados: {TOTAL_ENVIOS}");
        Console.WriteLine($"Efectividad general:        {efectividad:F2}% ({aptos} aptos)");
        Console.WriteLine($"Monto total asegurado:      ${montoAsegurado:F2}");
    }
}
