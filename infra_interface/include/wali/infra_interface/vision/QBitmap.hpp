#ifndef HEAD_QBITMAP_HPP_
#define HEAD_QBITMAP_HPP_
#include <memory>
#include "QHalconTypeDef.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <cstring>

namespace QF
{
#pragma pack(push, 1)  // 禁用结构体对齐，确保字节序列紧凑

    // BMP 文件头结构
    struct BMPFileHeader {
        uint16_t fileType;         // 文件类型，通常为 0x4D42（'BM'）
        uint32_t fileSize;         // 文件大小
        uint16_t reserved1;        // 保留字段
        uint16_t reserved2;        // 保留字段
        uint32_t dataOffset;       // 数据偏移量
    };

    // BMP 信息头结构
    struct BMPInfoHeader {
        uint32_t headerSize;       // 信息头大小
        int32_t width;             // 图像宽度
        int32_t height;            // 图像高度
        uint16_t planes;           // 色彩平面数，必须为 1
        uint16_t bitsPerPixel;     // 每像素的位数（例如 24 位 RGB）
        uint32_t compression;      // 压缩类型，0 表示无压缩
        uint32_t imageSize;        // 图像数据大小
        int32_t xResolution;       // 水平分辨率
        int32_t yResolution;       // 垂直分辨率
        uint32_t colorsUsed;       // 调色板颜色数量
        uint32_t importantColors;  // 重要颜色数量
    };

    enum  class QBitmapFormat
    {
        NONE    //无效
        ,BYTE=1//单通道图像
        ,RGB=3//三通道
    };


    // 位图像素类
    class WALI_VISION_API QBitmap {
    public:
        int32_t width_, height_;
        std::vector<uint8_t> data_; // 存储图像数据（像素）
        /// @brief 像素通道，默认单通道
        QF::QBitmapFormat format_ = QBitmapFormat::BYTE;
        // 移动构造函数
        QBitmap(QBitmap&& other) noexcept;
        //默认构造
        QBitmap();
        // 拷贝构造函数
        QBitmap(const QBitmap& other);
        /// @brief 从文件加载
        /// @param fileName 文件名
        /// @return 是否加载成功
        bool Load(const std::string& fileName);
        /// @brief 保存到文件（三通道）
        /// @param fileName 文件名
        void Save(const std::string& fileName);
        /// @brief 获得其中像素（三通道）
        /// @param x 坐标x
        /// @param y 坐标y
        /// @return 返回像素指针，修改同步改变
        uint8_t* GetPixel(int x, int y);
        /// @brief 设置像素颜色（三通道）
        /// @param x 坐标x
        /// @param y 坐标y
        /// @param r 颜色R
        /// @param g 颜色G
        /// @param b 颜色B
        void SetPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b);
  
        // 拷贝赋值操作符
        QBitmap& operator=(const QBitmap& other);
        // 移动赋值操作符
        QBitmap& operator=(QBitmap&& other) noexcept;
        /// @brief 设置图像宽高
        /// @param newWidth 新的高度
        /// @param newHeight 新的宽度
        void SetSize(int32_t newWidth, int32_t newHeight);
        /// @brief  设置图像数据
        /// @param newData 新的数据
        void SetData(std::vector<uint8_t>&& newData);
        // 获取图像数据
        const std::vector<uint8_t>& GetData()const;
        /// @brief 获得通道数
        /// @return 
        QF::QINT GetChannels()const;
    };

#pragma pack(pop)  // 恢复结构体对齐



}
#endif//HEAD_QBITMAP_HPP_