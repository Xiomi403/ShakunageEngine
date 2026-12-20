// stb_image の中身を、このファイルで1回だけ作る
// ほかのファイルは stb_image.h を include すると、宣言だけが見える
// 読む形式を PNG と JPG に絞り、ファイルは Texture が開いて渡すので、stb_image のファイル読み込みは外して軽くする
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
