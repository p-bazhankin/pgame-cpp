#include "MemStream.h"
#include <string.h>

namespace io {
	Stream& MemStream::seek(StreamPos base, ssize offset) {
		switch (base) {
		case beg:
			m_cur = offset;
			m_cur = m_cur >= 0 ? m_cur : 0;
			if (m_cur >= m_size) {
				m_flags |= ST_EOF;
				m_cur = m_size;
			}
			else m_flags &= ~ST_EOF;
			break;
		case cur:
			m_cur += offset;
			m_cur = m_cur >= 0 ? m_cur : 0;
			if (m_cur >= m_size) {
				m_flags |= ST_EOF;
				m_cur = m_size;
			}
			else m_flags &= ~ST_EOF;
			break;
		case end:
			m_cur = m_size + offset;
			m_cur = m_cur >= 0 ? m_cur : 0;
			if (m_cur >= m_size) {
				m_flags |= ST_EOF;
				m_cur = m_size;
			}
			else m_flags &= ~ST_EOF;
			break;
		}
		return *this;
	}
	ssize MemStream::tell() {
		return m_cur;
	}
	Stream& MemStream::read(byte* buf, ssize size) {
		m_count = 0;
		if (size <= 0) return *this;
		ssize copied;
		for (copied = 0; copied < size && m_cur < m_size; copied++, m_cur++, m_count++) {
			buf[copied] = m_data[m_cur];
		}
		if (m_cur = m_size) m_flags |= ST_EOF;
		for (; copied < size; copied++) {
			buf[copied] = 0;
		}
		return *this;
	}
	Stream& MemStream::write(byte* buf, ssize size) {
		m_count = 0;
		if (size <= 0) return *this;
		ssize copied;
		for (copied = 0; copied < size && m_cur < m_size; copied++, m_cur++, m_count++) {
			m_data[m_cur] = buf[copied]
		}
		if (m_cur = m_size) m_flags |= ST_EOF;
		return *this;
	}
	ssize MemStream::count() {
		return m_count;
	}
	byte MemStream::get() {
		return m_cur < m_size ? m_data[m_cur++] : 0;
	}
	byte MemStream::peek() {
		return m_cur < m_size ? m_data[m_cur] : 0;
	}
}