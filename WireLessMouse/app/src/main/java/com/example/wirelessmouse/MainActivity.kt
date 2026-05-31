package com.example.wirelessmouse

import android.content.Intent
import android.os.Bundle
import android.widget.Button
import android.widget.EditText
import android.widget.TextView
import androidx.activity.enableEdgeToEdge
import androidx.appcompat.app.AppCompatActivity
import androidx.core.view.ViewCompat
import androidx.core.view.WindowInsetsCompat

class MainActivity : AppCompatActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)
        findViewById<Button>(R.id.gotoMouseBtn).setOnClickListener {
            Intent(this, MouseActivity::class.java).also {
                it.putExtra("SERVER_HOSTNAME", findViewById<EditText>(R.id.hostname).text.toString())
                it.putExtra("SERVER_HOSTPORT", findViewById<EditText>(R.id.port).text.toString())
                startActivity(it)
            }
        }

    }
}