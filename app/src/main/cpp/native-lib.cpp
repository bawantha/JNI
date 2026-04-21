#include <jni.h>
#include <string>
#include <android/log.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>

#define LOG_TAG "SecuritySkills"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_jni_MainActivity_stringFromJNI(
        JNIEnv* env,
        jobject /* this */) {
    std::string hello = "Hello from C++";
    return env->NewStringUTF(hello.c_str());
}

// Demonstrate Socket Programming
extern "C" JNIEXPORT jstring JNICALL
Java_com_example_jni_MainActivity_testSocket(
        JNIEnv* env,
        jobject /* this */) {
    int sockfd;
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        return env->NewStringUTF("Socket creation failed");
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    servaddr.sin_addr.s_addr = inet_addr("8.8.8.8");

    // We won't actually connect to avoid blocking/network issues in this demo,
    // but this shows the setup.
    close(sockfd);
    return env->NewStringUTF("Socket created and closed successfully");
}

// Demonstrate Kernel/Process knowledge: Reading /proc/self/maps to show ASLR
extern "C" JNIEXPORT jstring JNICALL
Java_com_example_jni_MainActivity_getMemoryMap(
        JNIEnv* env,
        jobject /* this */) {
    FILE* fp = fopen("/proc/self/maps", "r");
    if (fp == NULL) {
        return env->NewStringUTF("Failed to read maps");
    }

    char line[256];
    std::string result = "Memory Maps (First few lines):\n";
    int count = 0;
    while (fgets(line, sizeof(line), fp) && count < 10) {
        result += line;
        count++;
    }
    fclose(fp);
    return env->NewStringUTF(result.c_str());
}

// Demonstrate pointer manipulation/Reverse Engineering context
extern "C" JNIEXPORT jstring JNICALL
Java_com_example_jni_MainActivity_checkSecurity(
        JNIEnv* env,
        jobject /* this */) {
    // Basic check for common debugger/RE indicators
    // (This is a simplified POC)
    if (access("/system/bin/su", F_OK) == 0) {
        return env->NewStringUTF("Rooted device detected");
    }
    return env->NewStringUTF("Device security check passed");
}
