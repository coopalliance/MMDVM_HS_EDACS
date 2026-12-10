/*
 *   Derived from M17TX.cpp, Copyright (C) 2015-2021 by Jonathan Naylor G4KLX
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 */

#include "Config.h"
#include "Globals.h"
#include "EDACSTX.h"

#include "EDACSDefines.h"

const uint8_t EDACS_DOTTING = 0xAAU;

CEDACSTX::CEDACSTX() :
m_buffer(300U),
m_poBuffer(),
m_last(),
m_poLen(0U),
m_poPtr(0U),
m_txDelay(24U),
m_delay(false),
m_repeat(false),
m_haveLast(false)
{
}

void CEDACSTX::process()
{
  if (m_poLen == 0U) {
    if (m_buffer.getData() >= EDACS_FRAME_LENGTH_BYTES) {
      for (uint8_t i = 0U; i < EDACS_FRAME_LENGTH_BYTES; i++) {
        m_poBuffer[i] = m_buffer.get();
        m_last[i] = m_poBuffer[i];
      }
      m_haveLast = true;
    } else if (m_repeat && m_haveLast && m_tx) {
      // Keep the carrier up and the control channel continuous
      for (uint8_t i = 0U; i < EDACS_FRAME_LENGTH_BYTES; i++)
        m_poBuffer[i] = m_last[i];
    } else {
      return;
    }

    if (!m_tx) {
      m_delay = true;
      m_poLen = m_txDelay;
    } else {
      m_delay = false;
      m_poLen = EDACS_FRAME_LENGTH_BYTES;
    }

    m_poPtr = 0U;
  }

  uint16_t space = io.getSpace();

  while (space > 8U) {
    if (m_delay)
      writeByte(EDACS_DOTTING);
    else
      writeByte(m_poBuffer[m_poPtr]);

    m_poPtr++;
    space -= 8U;

    if (m_poPtr >= m_poLen) {
      if (m_delay) {
        // Preamble done, now the queued frame
        m_delay = false;
        m_poPtr = 0U;
        m_poLen = EDACS_FRAME_LENGTH_BYTES;
      } else {
        m_poPtr = 0U;
        m_poLen = 0U;
        return;
      }
    }
  }
}

uint8_t CEDACSTX::writeData(const uint8_t* data, uint8_t length)
{
  if (length < 1U)
    return 4U;

  if (data[0U] == EDACS_TAG_STOP) {
    m_repeat = false;
    return 0U;
  }

  if (length != (EDACS_FRAME_LENGTH_BYTES + 1U))
    return 4U;

  if (m_buffer.getSpace() < EDACS_FRAME_LENGTH_BYTES)
    return 5U;

  m_repeat = (data[0U] == EDACS_TAG_REPEAT);

  for (uint8_t i = 0U; i < EDACS_FRAME_LENGTH_BYTES; i++)
    m_buffer.put(data[i + 1U]);

  return 0U;
}

void CEDACSTX::writeByte(uint8_t c)
{
  uint8_t bit;

  for (uint8_t i = 0U; i < 8U; i++, c <<= 1) {
    bit = (c & 0x80U) ? 1U : 0U;
    io.write(&bit, 1);
  }
}

void CEDACSTX::setTXDelay(uint8_t delay)
{
  m_txDelay = 24U + uint16_t(delay) * 12U;         // 20 ms + tx delay, in bytes at 9600 bit/s
}

uint8_t CEDACSTX::getSpace() const
{
  return m_buffer.getSpace() / EDACS_FRAME_LENGTH_BYTES;
}
