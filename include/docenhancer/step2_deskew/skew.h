/// \file skew.h
/// \brief Schnittstellen für Deskew (Schiefekorrektur).
///
/// Implementiert:
/// - Schätzung des Schiefewinkels über Varianz von Projektionsprofilen.
/// - Rotation des Grauwertbildes mit bilinearer Interpolation.
///
/// Nutzung: Zuerst `estimate_skew_deg` aufrufen, dann `deskew_rotate`
/// mit dem negativen Winkel.
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Schätzung der Schieflage in Grad über Profil-Varianz.
    ///
    /// Idee: Drehe Bild in Winkelschritten, berechne Projektion auf die
    /// y-Achse und wähle den Winkel mit maximaler Varianz der Zeilensummen.
    ///
    /// \param gray Grauwertbild (0..255, float, Länge = w*h)
    /// \param w,h  Bildabmessungen
    /// \param max_abs_deg Maximaler Suchwinkel (z. B. 12°)
    /// \param step_deg    Schrittweite für Grobsuche (z. B. 0.5°)
    /// \param refine_deg  Schrittweite für Feinsuche (z. B. 0.1°)
    /// \return Geschätzter Winkel in Grad (positiv = gegen Uhrzeigersinn)
    float estimate_skew_deg(const std::vector<float>& gray, int w, int h,
                            float max_abs_deg = 12.0f,
                            float step_deg     = 0.5f,
                            float refine_deg   = 0.1f);

    /// \brief Rotation des Graubildes um Winkel angle_deg (Grad).
    ///
    /// \param in Eingabebild (Graustufen, Länge = w*h)
    /// \param out Ausgabebild (neu alloziert, Größe w*h)
    /// \param w,h Abmessungen
    /// \param angle_deg Rotationswinkel (Grad, gegen Uhrzeigersinn)
    /// \param fill Grauwert zum Füllen außerhalb des Ursprungsbilds (Default: 255 = weiß)
    /// \throws std::runtime_error bei ungültigen Parametern
    void deskew_rotate(const std::vector<float>& in, std::vector<float>& out,
                       int w, int h, float angle_deg, float fill = 255.0f);

} // namespace docenhancer
