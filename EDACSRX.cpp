/*
 *   Derived from M17RX.cpp, Copyright (C) 2015-2021 by Jonathan Naylor G4KLX
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 */

#include "Config.h"
#include "Globals.h"
#include "EDACSRX.h"
#include "Utils.h"

const uint8_t BIT_MASK_TABLE_EDACS[] = {0x80U, 0x40U, 0x20U, 0x10U, 0x08U, 0x04U, 0x02U, 0x01U};

#define WRITE_BIT_EDACS(p,i,b) p[(i)>>3] = (b) ? (p[(i)>>3] | BIT_MASK_TABLE_EDACS[(i)&7]) : (p[(i)>>3] & ~BIT_MASK_TABLE_EDACS[(i)&7])

CEDACSRX::CEDACSRX() :
m_state(EDACSRXS_NONE),
m_bitBuffer(0U),
m_outBuffer(),
m_bufferPtr(0U),
m_inverted(false)
{
}

void CEDACSRX::reset()
{
  m_state     = EDACSRXS_NONE;
  m_bitBuffer = 0U;
  m_bufferPtr = 0U;
  m_inverted  = false;
}

void CEDACSRX::databit(bool bit)
{
  if (m_state == EDACSRXS_DATA)
    processData(bit);
  else
    processNone(bit);
}

void CEDACSRX::processNone(bool bit)
{
  m_bitBuffer <<= 1;
  if (bit)
    m_bitBuffer |= 0x01U;

  uint64_t window = m_bitBuffer & EDACS_SYNC_MASK;

  // The demodulator polarity is not guaranteed, so accept the inverted sync too
  bool match    = countBits64(window ^ EDACS_SYNC_PATTERN) <= EDACS_MAX_SYNC_ERRS;
  bool matchInv = !match && countBits64(window ^ (~EDACS_SYNC_PATTERN & EDACS_SYNC_MASK)) <= EDACS_MAX_SYNC_ERRS;

  if (match || matchInv) {
    m_inverted  = matchInv;
    m_bufferPtr = 0U;
    m_state     = EDACSRXS_DATA;
    ::memset(m_outBuffer, 0x00U, sizeof(m_outBuffer));
    io.setDecode(true);
  }
}

void CEDACSRX::processData(bool bit)
{
  if (m_inverted)
    bit = !bit;

  // Byte 0 is the flag byte, payload starts at byte 1
  WRITE_BIT_EDACS((m_outBuffer + 1U), m_bufferPtr, bit);

  m_bufferPtr++;
  if (m_bufferPtr >= EDACS_PAYLOAD_BITS) {
    m_outBuffer[0U] = m_inverted ? 0x01U : 0x00U;

    serial.writeEDACSData(m_outBuffer, EDACS_PAYLOAD_LENGTH_BYTES + 1U);

    // Frames follow each other directly, so go straight back to hunting
    reset();
    io.setDecode(false);
  }
}
