/*
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 */

#if !defined(EDACSRX_H)
#define  EDACSRX_H

#include "EDACSDefines.h"

enum EDACSRX_STATE {
  EDACSRXS_NONE,
  EDACSRXS_DATA
};

class CEDACSRX {
public:
  CEDACSRX();

  void databit(bool bit);

  void reset();

private:
  EDACSRX_STATE m_state;
  uint64_t      m_bitBuffer;
  uint8_t       m_outBuffer[EDACS_PAYLOAD_LENGTH_BYTES + 1U];
  uint16_t      m_bufferPtr;
  bool          m_inverted;

  void processNone(bool bit);
  void processData(bool bit);
};

#endif
