// UdpSocket.kt
package com.example.wirelessmouse

import kotlinx.coroutines.*
import java.net.DatagramPacket
import java.net.DatagramSocket
import java.net.InetAddress
import java.nio.ByteBuffer
import java.nio.ByteOrder

class UdpSocket(private val host: String, private val port: Int) {

    private var socket: DatagramSocket? = null
    private val scope = CoroutineScope(Dispatchers.IO + SupervisorJob())



    fun connect() {
        scope.launch {
            socket = DatagramSocket()
        }
    }

    fun sendMouseData(
        x: Float,
        y: Float,
        leftClick: Boolean = false,
        rightClick: Boolean = false,
    ) {
        scope.launch {
            val sock = socket ?: return@launch
            val header = "SLMCP".toByteArray(Charsets.US_ASCII)
            val data = ByteBuffer
                .allocate(header.size + Float.SIZE_BYTES + Float.SIZE_BYTES + 1 + 1)
                .order(ByteOrder.LITTLE_ENDIAN)
                .put(header)
                .putFloat(x)
                .putFloat(y)
                .put(if (rightClick) 1 else 0)
                .put(if (leftClick) 1 else 0)
                .array()
            sock.send(DatagramPacket(data, data.size, InetAddress.getByName(host), port))
        }
    }

    fun close() {
        scope.cancel()
        socket?.close()
        socket = null
    }
}