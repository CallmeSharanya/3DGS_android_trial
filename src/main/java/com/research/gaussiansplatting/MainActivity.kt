package com.research.gaussiansplatting

import android.app.Activity
import android.content.Intent
import android.net.Uri
import android.os.Bundle
import android.view.Surface
import android.view.SurfaceView
import android.widget.Button
import android.widget.TextView
import android.widget.Toast
import androidx.appcompat.app.AppCompatActivity
import java.io.File
import java.io.FileOutputStream

class MainActivity : AppCompatActivity() {

    private lateinit var surfaceView: SurfaceView
    private lateinit var renderer: GaussianRenderer
    private lateinit var btnLoadModel: Button
    private lateinit var tvFps: TextView
    private lateinit var tvGaussianCount: TextView

    companion object {
        private const val PICK_PLY_FILE = 1

        init {
            System.loadLibrary("gaussiansplatting")
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        // Initialize views
        surfaceView = findViewById(R.id.gl_surface_view)
        btnLoadModel = findViewById(R.id.btn_load_model)
        tvFps = findViewById(R.id.tv_fps)
        tvGaussianCount = findViewById(R.id.tv_gaussian_count)

        // Create and set renderer
        renderer = GaussianRenderer()
        renderer.setFpsCallback { fps ->
            runOnUiThread {
                tvFps.text = "FPS: %.1f".format(fps)
            }
        }

        // Setup surface for Vulkan rendering
        surfaceView.holder.addCallback(object : android.view.SurfaceHolder.Callback {
            override fun surfaceCreated(holder: android.view.SurfaceHolder) {
                // Create Vulkan surface
                renderer.createSurface(holder.surface)
                
                // Initialize Vulkan renderer
                renderer.init()
                
                // Start rendering
                renderer.startRendering()
            }

            override fun surfaceChanged(holder: android.view.SurfaceHolder, format: Int, width: Int, height: Int) {
                renderer.resize(width, height)
            }

            override fun surfaceDestroyed(holder: android.view.SurfaceHolder) {
                renderer.stopRendering()
                renderer.cleanup()
            }
        })

        // Setup camera controller for touch input
        val cameraController = CameraController(renderer)
        surfaceView.setOnTouchListener(cameraController)

        // Setup file picker button
        btnLoadModel.setOnClickListener {
            val intent = Intent(Intent.ACTION_GET_CONTENT)
            intent.type = "*/*"
            intent.addCategory(Intent.CATEGORY_OPENABLE)
            startActivityForResult(
                Intent.createChooser(intent, "Select PLY Model"),
                PICK_PLY_FILE
            )
        }
    }

    override fun onActivityResult(requestCode: Int, resultCode: Int, data: Intent?) {
        super.onActivityResult(requestCode, resultCode, data)

        if (requestCode == PICK_PLY_FILE && resultCode == Activity.RESULT_OK) {
            data?.data?.let { uri ->
                loadPLYFile(uri)
            }
        }
    }

    private fun loadPLYFile(uri: Uri) {
        try {
            // Copy file to app's internal storage
            val inputStream = contentResolver.openInputStream(uri)
            val file = File(filesDir, "model.ply")
            val outputStream = FileOutputStream(file)

            inputStream?.use { input ->
                outputStream.use { output ->
                    input.copyTo(output)
                }
            }

            // Load the PLY file in the renderer
            val gaussianCount = renderer.loadPLYModel(file.absolutePath)

            if (gaussianCount > 0) {
                tvGaussianCount.text = "Gaussians: $gaussianCount"
                Toast.makeText(this, "Model loaded: $gaussianCount Gaussians", Toast.LENGTH_SHORT).show()
            } else {
                Toast.makeText(this, "Failed to load model", Toast.LENGTH_SHORT).show()
            }

        } catch (e: Exception) {
            e.printStackTrace()
            Toast.makeText(this, "Error loading file: ${e.message}", Toast.LENGTH_SHORT).show()
        }
    }

    override fun onResume() {
        super.onResume()
        // Vulkan rendering is handled by the surface callback
    }

    override fun onPause() {
        super.onPause()
        // Vulkan rendering is handled by the surface callback
    }
}