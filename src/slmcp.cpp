#include "slmcp.h"

SLMCP::Message::Message(char *buffer) : m_buffer(buffer), m_offset(0) {}

void SLMCP::Message::parse_chunk(void *dest, size_t n_bytes)
{
    std::memcpy(dest, m_buffer + m_offset, n_bytes);
    m_offset += n_bytes;
}

SLMCP::message_type SLMCP::Message::deserialize()
{
    SLMCP::message_type msg{};
    parse_chunk(msg.protocol_name, PROTOCOL_NAME_SIZE);
    parse_chunk(&msg.x_coord, sizeof(float));
    parse_chunk(&msg.y_coord, sizeof(float));
    parse_chunk(&msg.right_click, CLICK_SIZE);
    parse_chunk(&msg.left_click, CLICK_SIZE);
    return msg;
}