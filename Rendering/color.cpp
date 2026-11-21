#include "color.h"

#include <limits>

const Color Color::kBlack = Color(0.0f);
const Color Color::kWhite = Color(255.0f);
const Color Color::kOnes = Color(1.0f);
const Color Color::kMaxColor = Color(std::numeric_limits<float>::max());