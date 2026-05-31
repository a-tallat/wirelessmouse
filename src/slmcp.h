#include <cstdint>
#include <cstddef>
#include <cstring>

#pragma once
#define PROTOCOL_NAME_SIZE 5
#define CLICK_SIZE 1

namespace SLMCP
{

    struct message_type
    {
        char protocol_name[PROTOCOL_NAME_SIZE];
        int right_click;
        int left_click;
        float x_coord;
        float y_coord;
    };

    class Message
    {
        char *m_buffer;
        size_t m_offset;
        size_t n_bytes;

    public:
        Message(char *buffer);
        void parse_chunk(void *dest, size_t n_bytes);
        message_type deserialize();
    };
}
