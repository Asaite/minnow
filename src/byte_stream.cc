#include "byte_stream.hh"
#include "debug.hh"

using namespace std;

ByteStream::ByteStream( uint64_t capacity )
  : capacity_( capacity )
  , container_( "" )
  , is_closed_( false )
  , stream_error_( "" )
  , pushed_bytes_( 0 )
  , poped_bytes_( 0 )
  , error_( false )
{}

// Push data to stream, but only as much as available capacity allows.
void Writer::push( string data )
{
  if ( is_closed_ ) {
    return;
  }

  uint64_t current_data_size = container_.size();
  uint64_t to_add_data_size = data.size();

  if ( current_data_size >= capacity_ ) {
    return;
  }

  uint64_t capable_data_size = std::min( to_add_data_size, capacity_ - current_data_size );
  pushed_bytes_ += capable_data_size;
  container_ += data.substr( 0, capable_data_size );
}

// Signal that the stream has reached its ending. Nothing more will be written.
void Writer::close()
{
  is_closed_ = true;
}

// Has the stream been closed?
bool Writer::is_closed() const
{
  return is_closed_;
}

// How many bytes can be pushed to the stream right now?
uint64_t Writer::available_capacity() const
{
  return capacity_ - static_cast<uint64_t>( container_.size() );
}

// Total number of bytes cumulatively pushed to the stream
uint64_t Writer::bytes_pushed() const
{
  return pushed_bytes_;
}

// Peek at the next bytes in the buffer -- ideally as many as possible.
// It's not required to return a string_view of the *whole* buffer, but
// if the peeked string_view is only one byte at a time, it will probably force
// the caller to do a lot of extra work.
string_view Reader::peek() const
{
  if ( !container_.empty() ) {
    return std::string_view( container_ );
  }
  return {};
}

// Remove `len` bytes from the buffer.
void Reader::pop( uint64_t len )
{
  uint64_t container_size = container_.size();
  if ( container_size == 0 ) {
    return;
  }

  uint64_t pop_size = std::min( len, container_size );
  container_ = container_.substr( pop_size );
  poped_bytes_ += pop_size;
}

// Is the stream finished (closed and fully popped)?
bool Reader::is_finished() const
{
  return is_closed_ && pushed_bytes_ == poped_bytes_;
}

// Number of bytes currently buffered (pushed and not popped)
uint64_t Reader::bytes_buffered() const
{
  return container_.size();
}

// Total number of bytes cumulatively popped from stream
uint64_t Reader::bytes_popped() const
{
  return poped_bytes_;
}
