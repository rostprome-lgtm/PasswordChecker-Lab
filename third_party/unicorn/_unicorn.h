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

#include <stdint.h>
#define UNICORN_LITTLE_ENDIAN
#define UNICORN_STACK_BUFFER_SIZE 32
typedef uint32_t unichar;
#define UNICORN_HAVE_C_MEMORY_ROUTINES
#define UNICORN_FEATURE_ENCODING_UTF8
#define UNICORN_FEATURE_GC
