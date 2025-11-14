/*
 * Copyright (c) 2025 OceanBase.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef OCEANBASE_SHARE_OB_HIVE_HLL_CONSTANTS_H_
#define OCEANBASE_SHARE_OB_HIVE_HLL_CONSTANTS_H_

#include <cstdint>
#include <cmath>

namespace oceanbase {
namespace share {

class ObHiveHLLConstants {
public:
  // Range of register index bits
  static const int32_t MIN_P_VALUE = 4;
  static const int32_t MAX_P_VALUE = 16;

  // Constants for SPARSE encoding
  static const int32_t P_PRIME_VALUE = 25;
  static const int32_t Q_PRIME_VALUE = 6;

  // Data for HLL++ bias correction
  static const int32_t K_NEAREST_NEIGHBOR = 6;

  // Threshold data for bias correction
  static const int32_t THRESHOLD_DATA_SIZE = 15;
  static const double THRESHOLD_DATA[THRESHOLD_DATA_SIZE];

  // Raw estimate data for bias correction (precision 4 to 18)
  static const int32_t RAW_ESTIMATE_DATA_PRECISION_COUNT = 15;
  static const int32_t RAW_ESTIMATE_DATA_MAX_SIZE = 201;
  static const double RAW_ESTIMATE_DATA[RAW_ESTIMATE_DATA_PRECISION_COUNT]
                                       [RAW_ESTIMATE_DATA_MAX_SIZE];

  // Bias data for bias correction (precision 4 to 18)
  static const double BIAS_DATA[RAW_ESTIMATE_DATA_PRECISION_COUNT]
                               [RAW_ESTIMATE_DATA_MAX_SIZE];

  // Inverse power of 2 data for calculations
  static const int32_t INVERSE_POW2_DATA_SIZE = 64;
  static const double INVERSE_POW2_DATA[INVERSE_POW2_DATA_SIZE];

  static double get_inverse_pow2_data(int32_t index) {
    if (index < 0 || index >= INVERSE_POW2_DATA_SIZE) {
      return std::pow(2.0, -index);
    }
    return INVERSE_POW2_DATA[index];
  }

private:
  ObHiveHLLConstants() = delete;
  ~ObHiveHLLConstants() = delete;
  ObHiveHLLConstants(const ObHiveHLLConstants&) = delete;
  ObHiveHLLConstants& operator=(const ObHiveHLLConstants&) = delete;
};

} // namespace share
} // namespace oceanbase

#endif // OCEANBASE_SHARE_OB_HIVE_HLL_CONSTANTS_H_