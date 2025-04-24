package com.example.matrix_calculator

import android.os.Bundle
import android.widget.*
import androidx.appcompat.app.AppCompatActivity

class MainActivity : AppCompatActivity() {
    // Declare the native method
    external fun calculateMatrix(op: String, mat1: String, mat2: String): String

    init {
        // Load the native library
        System.loadLibrary("matrix_calculator")
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        val input1 = findViewById<EditText>(R.id.matrixInput1)
        val input2 = findViewById<EditText>(R.id.matrixInput2)
        val resultText = findViewById<TextView>(R.id.resultText)

        findViewById<Button>(R.id.addButton).setOnClickListener {
            val mat1 = input1.text.toString()
            val mat2 = input2.text.toString()
            resultText.text = calculateMatrix("add", mat1, mat2)
        }

        findViewById<Button>(R.id.subButton).setOnClickListener {
            val mat1 = input1.text.toString()
            val mat2 = input2.text.toString()
            resultText.text = calculateMatrix("sub", mat1, mat2)
        }

        findViewById<Button>(R.id.mulButton).setOnClickListener {
            val mat1 = input1.text.toString()
            val mat2 = input2.text.toString()
            resultText.text = calculateMatrix("mul", mat1, mat2)
        }

        findViewById<Button>(R.id.divButton).setOnClickListener {
            val mat1 = input1.text.toString()
            val mat2 = input2.text.toString()
            resultText.text = calculateMatrix("div", mat1, mat2)
        }
    }
}
