package com.example.voicechangedemo

import android.content.pm.PackageManager
import android.os.Bundle
import android.os.Environment
import android.util.Log
import android.view.View
import android.widget.Toast
import androidx.activity.result.contract.ActivityResultContracts
import androidx.appcompat.app.AppCompatActivity
import androidx.core.content.ContextCompat
import androidx.lifecycle.lifecycleScope
import com.example.voicechangedemo.databinding.ActivityMainBinding
import com.example.voicechangedemo.utils.EffectUtils
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.launch
import org.fmod.FMOD
import java.io.File
import java.io.FileInputStream
import java.io.FileOutputStream
import java.io.InputStream

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding
    private lateinit var mDestPath: String
    private val testAudioPath = "xiaoai.mp3"

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)
        FMOD.init(this)
        checkPermission()
    }

    fun mFix(btn: View) {
        mDestPath = filesDir.absolutePath + File.separator + testAudioPath
                if (!File(mDestPath).exists()) {
                    Log.d(TAG, "mFix: 文件不存在")
                    return
                }
        lifecycleScope.launch(Dispatchers.IO) {
            val tempFile = File.createTempFile("bian_${System.currentTimeMillis() / 1000}", ".wav")
            when (btn.id) {
                R.id.ll_normal -> EffectUtils.playVoice(mDestPath, EffectUtils.MODE_NORMAL)
                R.id.ll_luoli -> EffectUtils.playVoice(mDestPath, EffectUtils.MODE_LUOLI)
                R.id.ll_dashu -> EffectUtils.playVoice(mDestPath, EffectUtils.MODE_DASHU)
                R.id.ll_jingsong -> EffectUtils.playVoice(mDestPath, EffectUtils.MODE_JINGSONG)
                R.id.ll_gaoguai -> EffectUtils.playVoice(mDestPath, EffectUtils.MODE_GAOGUAI)
                R.id.ll_kongling -> EffectUtils.generateVoiceFile(
                    mDestPath,
                    EffectUtils.MODE_KONGLING,
                    tempFile
                )
            }

            val externalFile = File(
                Environment.getExternalStoragePublicDirectory(Environment.DIRECTORY_DOWNLOADS),
                "output${System.currentTimeMillis() / 1000}.m4a"
            )
            try {
                FileInputStream(tempFile).use { `in` ->
                    FileOutputStream(externalFile).use { out ->
                        val buffer = ByteArray(1024)
                        var read: Int
                        while ((`in`.read(buffer).also { read = it }) != -1) {
                            out.write(buffer, 0, read)
                        }
                        Log.d(TAG, "apply:success ")
                    }
                }
            } catch (e: Exception) {
                Log.d(TAG, "apply:error ${e.message}")
                throw RuntimeException(e)
            }
        }
    }

    private fun init() {
        val destFile = File(mDestPath)
        if (destFile.exists()) return
        try {
            val inputStream: InputStream = assets.open(testAudioPath)
            val outputStream = FileOutputStream(destFile)
            val buffer = ByteArray(1024)
            var read: Int
            while (inputStream.read(buffer).also { read = it } != -1) {
                outputStream.write(buffer, 0, read)
            }
            inputStream.close()
            outputStream.flush()
            outputStream.close()
            Log.d(TAG, "Copy successful: destFilePath=$mDestPath")
        } catch (e: Exception) {
            e.printStackTrace()
            Log.d(TAG, "Copy failed: ${e.message}")
        }
    }

    private fun checkPermission() {
        val requestPermissionLauncher = registerForActivityResult(ActivityResultContracts.RequestMultiplePermissions()) { permissions ->
                val recordAudioGranted = permissions[AUDIO_PERMISSION] ?: false
                val readStorageGranted = permissions[STORAGE_PERMISSION] ?: false
                if (recordAudioGranted && readStorageGranted) {
                    Log.d(TAG, "申请权限通过")
                    init()
                } else {
                    Toast.makeText(this, "申请权限被拒绝", Toast.LENGTH_SHORT).show()
                }
            }
        val recordAudioPermission = ContextCompat.checkSelfPermission(this, AUDIO_PERMISSION)
        val readStoragePermission = ContextCompat.checkSelfPermission(this, STORAGE_PERMISSION)
        val allPermissionsGranted =
            recordAudioPermission == PackageManager.PERMISSION_GRANTED && readStoragePermission == PackageManager.PERMISSION_GRANTED
        if (allPermissionsGranted) {
            Log.d(TAG, "申请权限通过")
            init()
        } else {
            requestPermissionLauncher.launch(arrayOf(AUDIO_PERMISSION, STORAGE_PERMISSION))
        }
    }

    override fun onDestroy() {
        super.onDestroy()
        FMOD.close()
    }

    companion object {
        const val TAG = "MainActivity"
        const val AUDIO_PERMISSION = android.Manifest.permission.RECORD_AUDIO
        const val STORAGE_PERMISSION = android.Manifest.permission.READ_EXTERNAL_STORAGE
    }
}