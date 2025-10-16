package com.research.gaussiansplatting

import android.opengl.Matrix
import android.view.Surface

class GaussianRenderer {

    private var fpsCallback: ((Float) -> Unit)? = null
    private var lastTime = System.nanoTime()
    private var frameCount = 0

    // Camera matrices
    private val viewMatrix = FloatArray(16)
    private val projectionMatrix = FloatArray(16)

    // NEW: Model-specific properties derived from your Logcat output
    // These values tell the camera where to look.
    private val modelCenter = floatArrayOf(-3.25f, -5.25f, -23.63f)
    private val modelSize = 157.22f

    // Camera interaction parameters. These are controlled by CameraController.
    var cameraDistance = 1.0f // This will be reset, acts as a zoom multiplier
    var cameraRotationX = 15.0f // Start with a slight downward angle
    var cameraRotationY = 0.0f

    // JNI function declarations
    external fun nativeInit()
    external fun nativeResize(width: Int, height: Int)
    external fun nativeRender(viewMatrix: FloatArray, projectionMatrix: FloatArray)
    external fun nativeLoadPLY(path: String): Int
    external fun nativeCleanup()
    external fun nativeCreateSurface(surface: Surface)

    fun init() {
        nativeInit()
    }

    fun createSurface(surface: Surface) {
        nativeCreateSurface(surface)
    }

    fun resize(width: Int, height: Int) {
        val ratio = width.toFloat() / height.toFloat()
        // The near plane must be very close to see the model, and the far plane must be far enough to contain it.
        Matrix.frustumM(projectionMatrix, 0, -ratio, ratio, -1f, 1f, 0.1f, 1000f)

        nativeResize(width, height)
    }

    private var isRendering = false
    private var renderThread: Thread? = null

    fun startRendering() {
        if (isRendering) return
        
        isRendering = true
        renderThread = Thread {
            while (isRendering) {
                render()
                try {
                    Thread.sleep(16) // ~60 FPS
                } catch (e: InterruptedException) {
                    break
                }
            }
        }
        renderThread?.start()
    }

    fun stopRendering() {
        isRendering = false
        renderThread?.interrupt()
        renderThread = null
    }

    fun render() {
        calculateFPS()

        // Update the view matrix based on user interaction
        updateViewMatrix()

        // Render the scene via our native C++ code
        nativeRender(viewMatrix, projectionMatrix)
    }

    // NEW: This function resets the camera to perfectly frame the model
    private fun resetCamera() {
        // Set a good starting rotation
        cameraRotationX = 15.0f
        cameraRotationY = 0.0f
        // Set the zoom distance based on the model's largest dimension
        cameraDistance = modelSize * 1.5f // Start a bit zoomed out
    }

    fun loadPLYModel(path: String): Int {
        val count = nativeLoadPLY(path)
        if (count > 0) {
            // NEW: If the model loads successfully, reset the camera to frame it.
            resetCamera()
        }
        return count
    }

    // NEW: The logic here is completely updated to use the model's center and size.
    private fun updateViewMatrix() {
        // Extract model center for clarity
        val targetX = modelCenter[0]
        val targetY = modelCenter[1]
        val targetZ = modelCenter[2]

        // Calculate the camera's position (the "eye") in 3D space.
        // It orbits around the model's center point based on user rotation input.
        val eyeX = targetX + cameraDistance * Math.sin(Math.toRadians(cameraRotationY.toDouble())) * Math.cos(Math.toRadians(cameraRotationX.toDouble()))
        val eyeY = targetY + cameraDistance * Math.sin(Math.toRadians(cameraRotationX.toDouble()))
        val eyeZ = targetZ + cameraDistance * Math.cos(Math.toRadians(cameraRotationY.toDouble())) * Math.cos(Math.toRadians(cameraRotationX.toDouble()))

        // Use the calculated eye and target positions to create the final view matrix.
        Matrix.setLookAtM(
            viewMatrix, 0,
            eyeX.toFloat(), eyeY.toFloat(), eyeZ.toFloat(), // Eye position
            targetX, targetY, targetZ,                      // Look at target (center of the model)
            0f, 1f, 0f                                     // Up vector (Y is up)
        )
    }

    fun setFpsCallback(callback: (Float) -> Unit) {
        fpsCallback = callback
    }

    private fun calculateFPS() {
        frameCount++
        val currentTime = System.nanoTime()
        val elapsedTime = (currentTime - lastTime) / 1_000_000_000.0

        if (elapsedTime >= 1.0) {
            val fps = frameCount / elapsedTime
            fpsCallback?.invoke(fps.toFloat())
            frameCount = 0
            lastTime = currentTime
        }
    }

    fun cleanup() {
        stopRendering()
        nativeCleanup()
    }
}