/*
 *   EDACS control channel support for MMDVM_HS.
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 */

#if !defined(EDACSDEFINES_H)
#define  EDACSDEFINES_H

// Outbound control channel frame: 48 bit sync + 2 x 3 x 40 bit messages
const uint16_t EDACS_SYNC_BITS          = 48U;
const uint16_t EDACS_PAYLOAD_BITS       = 240U;
const uint8_t  EDACS_SYNC_LENGTH_BYTES  = 6U;
const uint8_t  EDACS_PAYLOAD_LENGTH_BYTES = 30U;
const uint8_t  EDACS_FRAME_LENGTH_BYTES = 36U;

// Sync pattern 0xAAAAA8EDAAAA (low 48 bits) and its complement
const uint64_t EDACS_SYNC_PATTERN       = 0xAAAAA8EDAAAAULL;
const uint64_t EDACS_SYNC_MASK          = 0xFFFFFFFFFFFFULL;

// TX tag byte (first byte of the serial payload)
const uint8_t  EDACS_TAG_FRAME          = 0x00U;   // send once
const uint8_t  EDACS_TAG_REPEAT         = 0x01U;   // send, then repeat until stopped
const uint8_t  EDACS_TAG_STOP           = 0x02U;   // cancel repeat

// Allowed bit errors in the 48 bit sync match
const uint8_t  EDACS_MAX_SYNC_ERRS      = 4U;

#endif
