#include "encrypt.h"


char* decrypt_file_xor(const char *filename, const char *key, int& size) {
    char *decrypted_data;
    int length = 0;
    std::fstream file;
    file.open(filename, std::ios::in | std::ios::binary);
    if (file.is_open()) {
        file.seekg(0, std::ios::end);
        length = file.tellg();
        file.seekg(0, std::ios::beg);
        decrypted_data = new char[length + 1];
        file.read(decrypted_data, length);
        file.close();
        size = length;
    }
    for (int i = 0; i < length; i++) {
        decrypted_data[i] ^= key[i % strlen(key)];
    }
    char *plain_text_data = new char[length + 1];
    memcpy(plain_text_data, decrypted_data, length);
    plain_text_data[length] = '\0';
    delete[] decrypted_data;
    return plain_text_data;
}

void encrypt_file_xor(const std::string& input_file, const std::string& output_file, const char key[])
{
    std::ifstream file_in(input_file, std::ios::binary);
    std::ofstream file_out(output_file, std::ios::binary);

    char c;
    size_t i = 0;
    while (file_in.get(c))
    {
        // 对数据字节和密钥字节进行异或
        c ^= key[i++];

        // 如果密钥字节已经使用完毕，重置i
        if (key[i] == '\0')
        {
            i = 0;
        }

        // 写入输出文件
        file_out.put(c);
    }

    file_in.close();
    file_out.close();
}
