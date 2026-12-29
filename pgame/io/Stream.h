#pragma once

#include "../TypeDef.h"

namespace io {
	enum StreamPos {
		POS_BEG,
		POS_CUR,
		POS_END
	};

	enum StreamFlags : uint8_t {
		ST_SEEK  = 0b0001,
		ST_READ  = 0b0010,
		ST_WRITE = 0b0100,
		ST_EOF   = 0b1000,
	};

	class Stream {
	protected:
		uint8_t m_flags;
	public:
		static constexpr StreamPos beg = POS_BEG;
		static constexpr StreamPos cur = POS_CUR;
		static constexpr StreamPos end = POS_END;

		bool f_seek() const {
			return (m_flags & ST_SEEK);
		}
		bool f_read() const {
			return (m_flags & ST_READ);
		}
		bool f_write() const {
			return (m_flags & ST_READ);
		}
		bool f_eof() const {
			return (m_flags & ST_EOF);
		}

		virtual Stream& seek(StreamPos base, ssize offset) = 0;
		virtual ssize tell() = 0;
		virtual Stream& read(byte* buf, ssize size) = 0;
		virtual Stream& write(byte* buf, ssize size) = 0;
		virtual ssize count() = 0;
		virtual byte get() = 0;
		virtual byte peek() = 0;
	};
}