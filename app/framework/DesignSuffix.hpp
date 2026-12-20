// SPDX-License-Identifier: MIT
#pragma once

// Gearhead CAM's design file extension (README.md, "The .ghcam file
// format"). A .ghcam file holds exactly the same JSON design format as a
// .mitcad file ("format": "mitcad" inside); only the name on disk differs.
// New designs are saved as .ghcam; .mitcad designs open, save, link, version
// and show in the Projects panel as before, so every existing design and
// project keeps working. One place for the rule: the C++ code asks these
// functions, the Rust core its own copy (mitcad_model_base::design_file).

#include <QFileInfo>
#include <QLatin1String>
#include <QString>
#include <QStringList>

namespace mitcad {

// The extension new designs get, without the dot.
inline QString designSuffix() { return QStringLiteral("ghcam"); }
// The same with its dot (".ghcam").
inline QString designDotSuffix() { return QStringLiteral(".ghcam"); }
// The extension of MitCad's designs, which Gearhead CAM keeps reading and
// writing.
inline QString legacyDesignSuffix() { return QStringLiteral("mitcad"); }

// Whether a suffix (without the dot, any case) names a design file.
inline bool isDesignSuffix(const QString& suffix) {
  return suffix.compare(QLatin1String("ghcam"), Qt::CaseInsensitive) == 0 ||
         suffix.compare(QLatin1String("mitcad"), Qt::CaseInsensitive) == 0;
}

// Whether a file name or path ends in a design extension (".ghcam" or
// ".mitcad", any case).
inline bool hasDesignSuffix(const QString& name) {
  return name.endsWith(QLatin1String(".ghcam"), Qt::CaseInsensitive) ||
         name.endsWith(QLatin1String(".mitcad"), Qt::CaseInsensitive);
}

// Whether a path is a design file by its extension.
inline bool isDesignPath(const QString& path) { return isDesignSuffix(QFileInfo(path).suffix()); }

// The length of the design extension a name ends with, its dot included
// (0 when it has none).
inline qsizetype designSuffixLength(const QString& name) {
  if (name.endsWith(QLatin1String(".ghcam"), Qt::CaseInsensitive)) {
    return 6;
  }
  if (name.endsWith(QLatin1String(".mitcad"), Qt::CaseInsensitive)) {
    return 7;
  }
  return 0;
}

// A name without its design extension ("bracket.ghcam" -> "bracket").
inline QString withoutDesignSuffix(const QString& name) { return name.left(name.size() - designSuffixLength(name)); }

// A name with the design extension: unchanged when it has one already,
// otherwise ".ghcam" added.
inline QString withDesignSuffix(const QString& name) {
  return hasDesignSuffix(name) ? name : name + designDotSuffix();
}

// Name filters for QDir and QDirIterator (both extensions).
inline QStringList designNameFilters() { return {QStringLiteral("*.ghcam"), QStringLiteral("*.mitcad")}; }

// The patterns of a file dialog's filter, in both spellings, as name
// filters match case-sensitively on Linux.
inline QString designFilterPatterns() { return QStringLiteral("*.ghcam *.GHCAM *.mitcad *.MITCAD"); }

} // namespace mitcad
