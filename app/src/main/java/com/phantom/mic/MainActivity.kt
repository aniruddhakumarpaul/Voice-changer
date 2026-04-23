package com.phantom.mic

import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import android.widget.Button
import android.widget.SeekBar
import android.widget.TextView

class MainActivity : AppCompatActivity() {

    // Load the native library
    companion object {
        init {
            System.loadLibrary("phantommic")
        }
    }

    // Native methods
    external fun startEngine()
    external fun stopEngine()
    external fun setPitch(pitch: Float)
    external fun installHooks()

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        val btnStart = findViewById<Button>(R.id.btnStart)
        val btnStop = findViewById<Button>(R.id.btnStop)
        val seekBarPitch = findViewById<SeekBar>(R.id.seekBarPitch)
        val txtPitch = findViewById<TextView>(R.id.txtPitch)
        
        val btnGirl = findViewById<Button>(R.id.btnGirl)
        val btnRobot = findViewById<Button>(R.id.btnRobot)
        val btnDeep = findViewById<Button>(R.id.btnDeep)
        val btnInject = findViewById<Button>(R.id.btnInject)

        btnStart.setOnClickListener { startEngine() }
        btnStop.setOnClickListener { stopEngine() }
        btnInject.setOnClickListener { installHooks() }

        btnGirl.setOnClickListener {
            setPitch(1.5f) // High pitch
            seekBarPitch.progress = 66
            txtPitch.text = "Profile: Girl"
        }

        btnRobot.setOnClickListener {
            setPitch(0.8f) // Low pitch + Metal (TODO in C++)
            seekBarPitch.progress = 20
            txtPitch.text = "Profile: Robot"
        }

        btnDeep.setOnClickListener {
            setPitch(0.6f) // Very low pitch
            seekBarPitch.progress = 6
            txtPitch.text = "Profile: Deep Voice"
        }

        seekBarPitch.setOnSeekBarChangeListener(object : SeekBar.OnSeekBarChangeListener {
            override fun onProgressChanged(seekBar: SeekBar?, progress: Int, fromUser: Boolean) {
                // Pitch range 0.5 to 2.0
                val pitch = 0.5f + (progress / 100f) * 1.5f
                txtPitch.text = "Pitch: %.2f".format(pitch)
                setPitch(pitch)
            }
            override fun onStartTrackingTouch(seekBar: SeekBar?) {}
            override fun onStopTrackingTouch(seekBar: SeekBar?) {}
        })
    }
}
