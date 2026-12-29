#pragma once
#include "Stream.h"

namespace io {

	class MemStream: virtual public Stream {
		::byte* m_data;
		::ssize m_size;
		::ssize m_cur;
		::ssize m_count;
	public:
		Stream& seek(StreamPos base, ::ssize offset);
		::ssize tell();
		Stream& read(::byte* buf, ::ssize size);
		Stream& write(::byte* buf, ::ssize size);
		::ssize count();
		::byte get();
		::byte peek();

		MemStream(::ssize size) :
			m_data { new ::byte[size] },
			m_size { size },
			m_cur { 0 } { }
		~MemStream() {
			delete m_data;
		}
	};

}
