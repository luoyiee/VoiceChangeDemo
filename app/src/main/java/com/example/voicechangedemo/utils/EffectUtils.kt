package com.example.voicechangedemo.utils

import java.io.File

/**
 * 参考自 https://github.com/xingfengwxx/QQVoiceChange
 * 只能生成.wav音频文件，输入音频文件不限
 *
 *
 * https://blog.csdn.net/A_thousand_miles/article/details/81150954
 * https://developer.aliyun.com/article/873681
 * https://cloud.tencent.com/developer/article/2542094
 * https://blog.csdn.net/S__y_p_/article/details/103453209
 * https://cloud.tencent.com/developer/article/1382283?from=15425&policyId=20240001&traceId=01k1dajxs9ymspnmbnh2hm7xzz&frompage=seopage
 * https://cloud.tencent.com/developer/article/2542094?from=15425&policyId=20240001&traceId=01k1dajxs9ymspnmbnh2hm7xzz&frompage=seopage
 */
object EffectUtils {

    //音效的类型
    const val MODE_NORMAL = 0
    const val MODE_LUOLI = 1
    const val MODE_DASHU = 2
    const val MODE_JINGSONG = 3
    const val MODE_GAOGUAI = 4
    const val MODE_KONGLING = 5

    private external fun fix(path: String, type: Int, outFile: File?)

    fun playVoice(filePath: String, type: Int) {
        fix(filePath, type, null) // Pass null for outFile
    }

    fun generateVoiceFile(inputFilePath: String, type: Int, outputFile: File) {
        fix(inputFilePath, type, outputFile)
    }

    init {
        System.loadLibrary("qqvoicechange")
    }
}