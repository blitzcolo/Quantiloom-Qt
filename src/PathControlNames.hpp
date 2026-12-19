/**
 * @file PathControlNames.hpp
 * @brief The words the path controls go by, in one place
 *
 * `renderer.sky_estimator = "traced"` and `renderer.radiance_terms = ["sun",
 * "sky"]` in a TOML, and the same strings in an MCP call, are one vocabulary
 * read at three boundaries -- the config manager, the tool handlers and the
 * window's menu -- so one translation serves all of them, the way SkyNames.hpp
 * does for the sky's directional model. The names of the radiance terms
 * themselves belong to the SDK (RadianceTermFromName / RadianceTermNames); what
 * is here is the estimator's two words and the step from a list of term names
 * to the mask the SDK holds.
 */

#pragma once

#include <renderer/PathControls.hpp>

#include <QString>
#include <QStringList>

#include <string>

namespace pathcontrolnames {

/// An unknown word falls back to the residual estimator, the SDK's default.
inline quantiloom::SkyEstimator skyEstimatorFromName(const QString& name) {
    return name == QLatin1String("traced") ? quantiloom::kSkyEstimatorTraced
                                           : quantiloom::kSkyEstimatorResidual;
}

inline QString skyEstimatorName(const quantiloom::SkyEstimator estimator) {
    return estimator == quantiloom::kSkyEstimatorTraced ? QStringLiteral("traced")
                                                        : QStringLiteral("residual");
}

/// The bits the names stand for. "all" stands for every bit, and a mask with
/// every bit set is returned as 0 -- the SDK's spelling of the beauty frame. A
/// name the SDK does not know contributes nothing and, when @p unknown is
/// given, is appended to it so the caller can refuse it.
inline quantiloom::u32 radianceTermMask(const QStringList& names,
                                        QStringList* unknown = nullptr) {
    quantiloom::u32 mask = 0;
    for (const QString& name : names) {
        const QString key = name.trimmed().toLower();
        if (key == QLatin1String("all")) {
            mask |= quantiloom::kRadianceTermAll;
            continue;
        }
        const quantiloom::u32 bit = quantiloom::RadianceTermFromName(key.toStdString());
        if (bit == 0) {
            if (unknown != nullptr) unknown->push_back(name);
            continue;
        }
        mask |= bit;
    }
    return mask == quantiloom::kRadianceTermAll ? 0u : mask;
}

/// One config spelling per bit set in @p mask, in bit order. Empty for 0,
/// which is every term.
inline QStringList radianceTermNames(const quantiloom::u32 mask) {
    QStringList names;
    for (quantiloom::u32 bit = quantiloom::kRadianceTermEmission;
         bit <= quantiloom::kRadianceTermOther; bit <<= 1) {
        if ((mask & bit) != 0) {
            names.push_back(QString::fromStdString(quantiloom::RadianceTermNames(bit)));
        }
    }
    return names;
}

}  // namespace pathcontrolnames
