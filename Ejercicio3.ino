using System;
using MySqlConnector;

class Ejercicio3MySqlConnector
{
    private static readonly string ConnectionString =
        "Server=localhost;Port=3306;Database=sistema_control;User ID=root;Password=tu_password;";

    // Consulta 1 (Ejercicio 1): Obtiene los paquetes DESCARTADOS de una zona especifica
    public static void ConsultarDescartesPorZona(string zona)
    {
        const string sql = @"
            SELECT id_paquete, tipo_producto, temperatura, destino, costo
            FROM envios_frio
            WHERE estado = 'DESCARTADO' AND destino = @zona;";

        try
        {
            using var connection = new MySqlConnection(ConnectionString);
            connection.Open();

            using var cmd = new MySqlCommand(sql, connection);
            cmd.Parameters.AddWithValue("@zona", zona);

            using var reader = cmd.ExecuteReader();
            Console.WriteLine($"\n--- Envios DESCARTADOS en {zona} ---");
            while (reader.Read())
            {
                string id = reader.GetString("id_paquete");
                string tipo = reader.GetString("tipo_producto");
                double temp = reader.GetDouble("temperatura");
                double costo = reader.GetDouble("costo");

                Console.WriteLine($"ID: {id} | Tipo: {tipo} | Temp: {temp:F1}°C | Costo: ${costo:F2}");
            }
        }
        catch (MySqlException ex)
        {
            Console.WriteLine($"Error de base de datos: {ex.Message}");
        }
    }

    // Consulta 2 (Ejercicio 2): Obtiene las habitaciones ocupadas y su ingreso en un piso dado
    public static void ConsultarOcupacionPorPiso(int piso)
    {
        const string sql = @"
            SELECT piso, habitacion, precio
            FROM habitaciones_hotel
            WHERE piso = @piso AND precio > 0
            ORDER BY habitacion;";

        try
        {
            using var connection = new MySqlConnection(ConnectionString);
            connection.Open();

            using var cmd = new MySqlCommand(sql, connection);
            cmd.Parameters.AddWithValue("@piso", piso);

            using var reader = cmd.ExecuteReader();
            double totalPiso = 0;
            Console.WriteLine($"\n--- Habitaciones ocupadas en Piso {piso} ---");

            while (reader.Read())
            {
                int hab = reader.GetInt32("habitacion");
                double precio = reader.GetDouble("precio");
                totalPiso += precio;
                Console.WriteLine($"Habitacion {hab}: ${precio:F2}");
            }

            Console.WriteLine($"Ingreso total registrado en Piso {piso}: ${totalPiso:F2}");
        }
        catch (MySqlException ex)
        {
            Console.WriteLine($"Error de base de datos: {ex.Message}");
        }
    }
}
