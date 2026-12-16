#ifndef RVL_SDK_GX_TEV_H
#define RVL_SDK_GX_TEV_H
#include <types.h>

#include <revolution/GX/GXTypes.h>
#ifdef __cplusplus
extern "C" {
#endif

#define GX_TEV_SET_OPCODE(cmd, opcode)                                         \
    GX_BITSET_FAST((cmd), (opcode), GX_TEV_OPCODE)

#define GX_TEV_OPCODE_SZ 8
#define GX_TEV_OPCODE_SHIFT 24

void GXSetTevOp(GXTevStageID id, GXTevMode mode);
/**
 * @~english @brief Sets the input colour sources for the given TEV stage.
 * @~japanese @brief 指定したTEVステージの入力カラーソースを設定する。
 *
 * @~english @param stage TEV stage ID
 * @~japanese @param stage TEVステージのID
 * @~english @param argA Input operand A
 * @~japanese @param argA 入力オペランドA
 * @~english @param argB Input operand B
 * @~japanese @param argB 入力オペランドB
 * @~english @param argC Input operand C
 * @~japanese @param argC 入力オペランドC
 * @~english @param argD Input operand D
 * @~japanese @param argD 入力オペランドD
 */
void GXSetTevColorIn(GXTevStageID stage, GXTevColorArg argA, GXTevColorArg argB,
                     GXTevColorArg argC, GXTevColorArg argD);
/**
 * @~english @brief Sets the input alpha sources for the given TEV stage.
 * @~japanese @brief 指定したTEVステージの入力アルファソースを設定する。
 *
 * @~english @param stage TEV stage ID
 * @~japanese @param stage TEVステージのID
 * @~english @param argA Input operand A
 * @~japanese @param argA 入力オペランドA
 * @~english @param argB Input operand B
 * @~japanese @param argB 入力オペランドB
 * @~english @param argC Input operand C
 * @~japanese @param argC 入力オペランドC
 * @~english @param argD Input operand D
 * @~japanese @param argD 入力オペランドD
 */
void GXSetTevAlphaIn(GXTevStageID stage, GXTevAlphaArg argA, GXTevAlphaArg argB,
                     GXTevAlphaArg argC, GXTevAlphaArg argD);
/**
 * @~english @brief Sets the colour combiner function for the given TEV stage.
 * @~japanese @brief TEVステージに関するカラーコンバイナ関数を設定する。
 *
 * @~english @param stage TEV stage ID
 * @~japanese @param stage TEVステージのID
 * @~english @param op TEV operation
 * @~japanese @param op TEV演算
 * @~english @param bias Bias value for addition and subtraction
 * @~japanese @param bias 加算と減算に関するバイアス値
 * @~english @param scale Scale value
 * @~japanese @param scale スケール値
 * @~english @param clamp Whether to clamp results of calculation to range of 0
 * to 255
 * @~japanese @param clamp 計算結果を0から255の範囲にクランプするかどうか
 * @~english @param outReg Output register
 * @~japanese @param outReg 出力レジスタ
 */
void GXSetTevColorOp(GXTevStageID stage, GXTevOp op, GXTevBias bias,
                     GXTevScale scale, GXBool clamp, GXTevRegID outReg);
/**
 * @~english @brief Sets the alpha combiner function for the given TEV stage.
 * @~japanese @brief TEVステージに関するアルファコンバイナ関数を設定する。
 *
 * @~english @param stage TEV stage ID
 * @~japanese @param stage TEVステージのID
 * @~english @param op TEV operation
 * @~japanese @param op TEV演算
 * @~english @param bias Bias value for addition and subtraction
 * @~japanese @param bias 加算と減算に関するバイアス値
 * @~english @param scale Scale value
 * @~japanese @param scale スケール値
 * @~english @param clamp Whether to clamp results of calculation to range of 0
 * to 255
 * @~japanese @param clamp 計算結果を0から255の範囲にクランプするかどうか
 * @~english @param outReg Output register
 * @~japanese @param outReg 出力レジスタ
 */
void GXSetTevAlphaOp(GXTevStageID stage, GXTevOp op, GXTevBias bias,
                     GXTevScale scale, GXBool clamp, GXTevRegID outReg);

/**
 * @~english @brief Writes a colour to a TEV register.
 * @~japanese @brief TEVレジスタにカラーを書き込む。
 *
 * @~english @param id TEV register ID
 * @~japanese @param id TEVレジスタのID
 * @~english @param color Colour value
 * @~japanese @param color カラー値
 */
void GXSetTevColor(GXTevRegID id, GXColor color);
/**
 * @~english @brief Writes a 10-bit colour to a TEV register.
 * @~japanese @brief TEVレジスタにカラーを書き込む。
 *
 * @~english @param id TEV register ID
 * @~japanese @param id TEVレジスタのID
 * @~english @param color 10-bit colour value
 * @~japanese @param color 10ビットカラー値
 */
void GXSetTevColorS10(GXTevRegID id, GXColorS10 color);

/**
 * @~english @brief Writes a colour to a TEV constant register.
 * @~japanese @brief TEV定数レジスタにカラーを書き込む。
 *
 * @~english @param id TEV constant register ID
 * @~japanese @param id TEV定数レジスタのID
 * @~english @param color Colour value
 * @~japanese @param color カラー値
 */
void GXSetTevKColor(GXTevKColorID id, GXColor color);
void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel);
void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel);
void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel rasSel,
                      GXTevSwapSel texSel);
void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan r,
                           GXTevColorChan g, GXTevColorChan b,
                           GXTevColorChan a);

/**
 * @~english @brief Configures TEV alpha comparison functions.
 * @~japanese @brief TEVのアルファ比較関数を設定する。
 *
 * @~english @param comp0 Comparison subfunction 0
 * @~japanese @param comp0 比較サブファンクション0
 * @~english @param ref0 Reference value for comp0
 * @~japanese @param ref0 comp0のための参照値
 * @~english @param op Operator for combining comp0 and comp1 results
 * @~japanese @param op comp0とcomp1の結果を組み合わせるための演算子
 * @~english @param comp1 Comparison subfunction 1
 * @~japanese @param comp1 比較サブファンクション1
 * @~english @param ref1 Reference value for comp1
 * @~japanese @param ref1 comp1のための参照値
 */
void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1,
                       u8 ref1);
/**
 * @~english @brief Configures Z texture operations.
 * @~japanese @brief Zテクスチャ処理を設定する。
 *
 * @~english @param op Z texture operation
 * @~japanese @param op Zテクスチャ処理
 * @~english @param fmt Z texel format
 * @~japanese @param fmt Zテクセルのフォーマット
 * @~english @param bias Bias value for addition and subtraction
 * @~japanese @param bias 加算と減算に関するバイアス値
 */
void GXSetZTexture(GXZTexOp op, GXTexFmt fmt, u32 bias);
/**
 * @~english @brief Sets the texture coordinate, texture map, and
 * rasterized colour to be used as inputs for the specified TEV stage.
 * @~japanese @brief
 * TEVステージの入力となるテクスチャ座標、テクスチャマップ、ラスタライズされるカラーを設定する。
 *
 * @~english @param stage TEV stage ID
 * @~japanese @param stage TEVステージのID
 * @~english @param coord Texture coordinate ID
 * @~japanese @param coord テクスチャ座標のID
 * @~english @param map Texture map ID
 * @~japanese @param map テクスチャマップID
 * @~english @param color Constant rasterized color value
 * @~japanese @param color 定数のラスタライズされたカラー値
 */
void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map,
                   GXChannelID color);
void GXSetNumTevStages(u8 num);

#ifdef __cplusplus
}
#endif
#endif
