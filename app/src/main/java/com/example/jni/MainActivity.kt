package com.example.jni

import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import com.example.jni.databinding.ActivityMainBinding

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        binding.btnSocket.setOnClickListener {
            binding.tvOutput.text = testSocket()
        }

        binding.btnMemory.setOnClickListener {
            binding.tvOutput.text = getMemoryMap()
        }

        binding.btnSecurity.setOnClickListener {
            binding.tvOutput.text = checkSecurity()
        }
    }

    /**
     * A native method that is implemented by the 'jni' native library,
     * which is packaged with this application.
     */
    external fun stringFromJNI(): String
    external fun testSocket(): String
    external fun getMemoryMap(): String
    external fun checkSecurity(): String

    companion object {
        // Used to load the 'jni' library on application startup.
        init {
            System.loadLibrary("jni")
        }
    }
}