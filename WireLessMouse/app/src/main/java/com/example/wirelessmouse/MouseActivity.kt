// MouseActivity.kt
package com.example.wirelessmouse

import android.annotation.SuppressLint
import android.os.Bundle
import android.view.MotionEvent
import android.view.View
import android.widget.Button
import androidx.appcompat.app.AppCompatActivity

class MouseActivity : AppCompatActivity() {

    private lateinit var udpSocket: UdpSocket

    private var lastX = 0f
    private var lastY = 0f
    private var cursorX = 0f
    private var cursorY = 0f

    @SuppressLint("ClickableViewAccessibility")
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_mouse)

        val hostname = intent.getStringExtra("SERVER_HOSTNAME") ?: return
        val hostport = intent.getIntExtra("SERVER_HOSTPORT", 9000)

        udpSocket = UdpSocket(hostname, hostport)
        udpSocket.connect()
        setupClickListeners()
        setupTouchpad()
    }

    private fun setupClickListeners() {
        findViewById<Button>(R.id.left_click).setOnClickListener {
            udpSocket.sendMouseData(cursorX, cursorY, leftClick = true)
        }
        findViewById<Button>(R.id.rght_click).setOnClickListener {
            udpSocket.sendMouseData(cursorX, cursorY, rightClick = true)
        }
    }

    @SuppressLint("ClickableViewAccessibility")
    private fun setupTouchpad() {
        findViewById<View>(R.id.rect_view).setOnTouchListener { view, event ->
            when (event.action) {
                MotionEvent.ACTION_DOWN -> {
                    lastX = event.x
                    lastY = event.y
                }
                MotionEvent.ACTION_MOVE -> {
                    val dx = (event.x - lastX) / view.width
                    val dy = (event.y - lastY) / view.height
                    lastX = event.x
                    lastY = event.y
                    cursorX = (cursorX + dx).coerceIn(0f, 1f)
                    cursorY = (cursorY + dy).coerceIn(0f, 1f)
                    udpSocket.sendMouseData(cursorX, cursorY)
                }
            }
            true
        }
    }

    override fun onDestroy() {
        super.onDestroy()
        udpSocket.close()
    }
}