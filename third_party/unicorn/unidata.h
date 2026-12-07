/*
 *  Unicorn - Embeddable Unicode Algorithms
 *  Copyright (c) 2024-2026 Railgun Labs
 *
 *  This software is dual-licensed: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License version 3 as
 *  published by the Free Software Foundation. For the terms of this
 *  license, see <https://www.gnu.org/licenses/>.
 *
 *  Alternatively, you can license this software under a proprietary
 *  license, as set out in <https://railgunlabs.com/unicorn/license/>.
 */

#ifndef UNICORN_DATA_H
#define UNICORN_DATA_H
#include "unicorn.h"
#define UNICODE_VERSION_MAJOR 17
#define UNICODE_VERSION_MINOR 0
#define UNICODE_VERSION_PATCH 0
#define UNICORN_OPTIMIZE_FOR_SIZE
struct CodepointData {
     uint8_t general_category;
};
const struct CodepointData *unicorn_get_codepoint_data(unichar cp);
#endif
