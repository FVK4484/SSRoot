// exInit_261211_7.hpp: apoyo para el ejercicio B del examen de prácticas del 11/12/2026 (T7).
// La marca de la web (flujo Zone.Identifier).
//
// Crea los datos de prueba y comprueba los resultados de cada apartado. No resuelve
// ningún apartado ni devuelve los resultados esperados: si algo no es correcto, explica
// por pantalla qué falla.
#pragma once
#include <stddef.h>
#include "sslib/c/CUtils.h"

namespace ss {

	class LIB_API exInit_261211_7
	{
	public:
		/// <summary>
		/// Borra la carpeta de pruebas, C:\tmp\ExB\descargas, si existe, y la vuelve a crear
		/// con sus archivos y sus marcas de la web.
		/// </summary>
		/// <returns>true si se ha creado todo correctamente</returns>
		bool CreaDescargas();

		/// <summary>
		/// Ruta de la carpeta de pruebas, sin barra final: C:\tmp\ExB\descargas
		/// </summary>
		const char* Carpeta() const;

		/// <summary>
		/// Número de archivos de la carpeta de pruebas, contando los de su subcarpeta.
		/// </summary>
		int NumArchivos() const;

		/// <summary>
		/// Ruta completa del archivo i de la carpeta de pruebas (0 &lt;= i &lt; NumArchivos()),
		/// en el mismo orden en que los devuelve FileSys::ArchivosEnDirectorio.
		/// </summary>
		/// <returns>nullptr si i no es válido</returns>
		const char* Archivo(int i) const;

		/// <summary>
		/// Apartado b. Comprueba la marca leída del archivo i
		/// (marca = LeeMarca(Archivo(i), buffer, tamBuffer), con un buffer en el que cabe).
		/// Si no es correcta, explica por pantalla qué falla.
		/// </summary>
		/// <param name="i">Número del archivo</param>
		/// <param name="marca">Marca leída; nullptr si se ha obtenido que no tiene marca</param>
		bool CompruebaMarca(int i, const char* marca) const;

		/// <summary>
		/// Apartado c. Número de marcas de prueba para ZonaInternet.
		/// </summary>
		int NumCasosZona() const;

		/// <summary>
		/// Apartado c. Texto de la marca de prueba j (0 &lt;= j &lt; NumCasosZona()).
		/// </summary>
		/// <returns>nullptr si j no es válido</returns>
		const char* CasoZona(int j) const;

		/// <summary>
		/// Apartado c. Comprueba el resultado de ZonaInternet con la marca de prueba j
		/// (internet = ZonaInternet(CasoZona(j))). Si no es correcto, explica por pantalla
		/// qué falla.
		/// </summary>
		bool CompruebaZonaInternet(int j, bool internet) const;

		/// <summary>
		/// Apartado d. Comprueba la carpeta de pruebas después de desbloquearla: qué archivos
		/// conservan la marca, que no ha cambiado el contenido de ningún archivo y que
		/// desbloqueados es el número de marcas que se han quitado. Si algo no es correcto,
		/// explica por pantalla qué falla.
		/// </summary>
		/// <param name="desbloqueados">Valor devuelto por Desbloquea</param>
		bool CompruebaDesbloqueo(int desbloqueados) const;
	};

} // namespace ss
