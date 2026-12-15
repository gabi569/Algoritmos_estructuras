using System;
using System.IO;

public record DatosPartida(string Jugador, int Nivel, int Puntaje, string Zona);

public class GestorPartidaTexto
{
    private readonly string _rutaArchivo;

    public GestorPartidaTexto(string rutaArchivo)
    {
        _rutaArchivo = rutaArchivo;
    }

    // Guarda o sobrescribe la partida completa (append = false sobrescribe el archivo)
    public void GuardarPartida(DatosPartida partida)
    {
        string? carpeta = Path.GetDirectoryName(_rutaArchivo);
        if (!string.IsNullOrEmpty(carpeta))
            Directory.CreateDirectory(carpeta);

        using StreamWriter writer = new StreamWriter(_rutaArchivo, append: false);
        writer.WriteLine($"Jugador={partida.Jugador}");
        writer.WriteLine($"Nivel={partida.Nivel}");
        writer.WriteLine($"Puntaje={partida.Puntaje}");
        writer.WriteLine($"Zona={partida.Zona}");
    }

    // Carga la partida desde el archivo de texto
    public DatosPartida? CargarPartida()
    {
        if (!File.Exists(_rutaArchivo))
            return null;

        string jugador = "Desconocido";
        int nivel = 1;
        int puntaje = 0;
        string zona = "Inicio";

        using StreamReader reader = new StreamReader(_rutaArchivo);
        string? linea;
        while ((linea = reader.ReadLine()) != null)
        {
            string[] partes = linea.Split('=', 2);
            if (partes.Length != 2) continue;

            string clave = partes[0].Trim();
            string valor = partes[1].Trim();

            switch (clave)
            {
                case "Jugador":
                    jugador = valor;
                    break;
                case "Nivel" when int.TryParse(valor, out int n):
                    nivel = n;
                    break;
                case "Puntaje" when int.TryParse(valor, out int p):
                    puntaje = p;
                    break;
                case "Zona":
                    zona = valor;
                    break;
            }
        }

        return new DatosPartida(jugador, nivel, puntaje, zona);
    }
}
