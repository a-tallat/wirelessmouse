#include <iostream>
#include <slmcp.h>
#include <udp.h>
#include <xtestmouse.h>

static constexpr size_t BUFFER_SIZE = 1024;
static constexpr size_t MIN_PACKET_LEN = PROTOCOL_NAME_SIZE + 2 * sizeof(float) + 2 * CLICK_SIZE;

static void handle_packet(char *buffer, ssize_t size, XTestMouse::XTestMouse &mouse)
{
	if (size < static_cast<ssize_t>(MIN_PACKET_LEN))
	{
		std::cerr << "Invalid packet size: " << size << '\n';
		return;
	}

	SLMCP::Message slmcp_msg(buffer);
	SLMCP::message_type msg = slmcp_msg.deserialize();
	auto [pn, right_click, left_click, x, y] = msg;

	std::cout << "X: " << x << " Y: " << y << '\n';

	mouse.move(x, y);

	if (left_click)
		mouse.handle_double_click();

	if (right_click)
		mouse.r_click();
}

int main()
{
	try
	{
		XTestMouse::XTestMouse mouse;
		UDP::Server server(9000);

		if (!server.bind())
			return 1;

		char buffer[BUFFER_SIZE];

		while (true)
		{
			ssize_t received = server.recv(buffer, BUFFER_SIZE);
			if (received < 0)
			{
				std::cerr << "recv failed\n";
				continue;
			}
			handle_packet(buffer, received, mouse);
		}
	}
	catch (const std::exception &e)
	{
		std::cerr << "Fatal: " << e.what() << '\n';
		return 1;
	}
}