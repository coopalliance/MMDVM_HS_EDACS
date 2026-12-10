/*
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 */

#if !defined(EDACSTX_H)
#define  EDACSTX_H

#include "Config.h"

#include "SerialRB.h"
#include "EDACSDefines.h"

class CEDACSTX {
public:
  CEDACSTX();

  // data[0] is a tag byte, followed by a 36 byte frame (sync + payload)
  uint8_t writeData(const uint8_t* data, uint8_t length);

  void process();

  void setTXDelay(uint8_t delay);

  uint8_t getSpace() const;

private:
  CSerialRB m_buffer;
  uint8_t   m_poBuffer[EDACS_FRAME_LENGTH_BYTES];
  uint8_t   m_last[EDACS_FRAME_LENGTH_BYTES];
  uint16_t  m_poLen;
  uint16_t  m_poPtr;
  uint16_t  m_txDelay;
  bool      m_delay;
  bool      m_repeat;
  bool      m_haveLast;

  void writeByte(uint8_t c);
};

#endif
