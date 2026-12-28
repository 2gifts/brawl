#include <ms/ms_tag_processor.h>
#include <ms/ms_text_writer_base.h>
#include <nw4r/ut/ut_algorithm.h>
#include <types.h>

namespace ms {

template <typename T>
void TagProcessorBase<T>::ProcessTab(ContextType* pCtx) {
    TextWriterBase<T>& rWriter = *pCtx->writer;

    int tabWidth = rWriter.GetTabWidth();
    if (tabWidth <= 0) {
        return;
    }

    f32 charWidth = rWriter.IsWidthFixed() ? rWriter.GetFixedWidth() : rWriter.GetFontWidth();

    f32 dx = rWriter.GetCursorX() - pCtx->x;
    f32 tabPixel = tabWidth * charWidth;
    int numTab = static_cast<int>(dx / tabPixel) + 1;
    f32 x = pCtx->x + (tabPixel * numTab);

    rWriter.SetCursorX(x);
}

template <typename T>
void TagProcessorBase<T>::ProcessLinefeed(ContextType* pCtx) {
    TextWriterBase<T>& rWriter = *pCtx->writer;

    f32 x = pCtx->x;
    f32 y = rWriter.GetCursorY() + rWriter.GetLineHeight();

    rWriter.SetCursor(x, y);
}

template <typename T>
typename TagProcessorBase<T>::Operation TagProcessorBase<T>::Process(u16 ch, ContextType* pCtx) {
    switch (ch) {
    case '\n':
        ProcessLinefeed(pCtx);
        return OPERATION_NEXT_LINE;

    case '\t':
        ProcessTab(pCtx);
        return OPERATION_NO_CHAR_SPACE;
    }

    return OPERATION_DEFAULT;
}

template <typename T>
typename TagProcessorBase<T>::Operation TagProcessorBase<T>::CalcRect(nw4r::ut::Rect* pRect, u16 ch, ContextType* pCtx) {
    switch (ch) {
    case '\n': {
        const TextWriterBase<T>& rWriter = *pCtx->writer;
        pRect->right = rWriter.GetCursorX();
        pRect->top = rWriter.GetCursorY();
        ProcessLinefeed(pCtx);
        pRect->left = rWriter.GetCursorX();
        pRect->bottom = rWriter.GetCursorY() + pCtx->writer->GetFontHeight();
        pRect->Normalize();
        return OPERATION_NEXT_LINE;
    }

    case '\t': {
        const TextWriterBase<T>& rWriter = *pCtx->writer;
        pRect->left = rWriter.GetCursorX();
        ProcessTab(pCtx);
        pRect->right = rWriter.GetCursorX();
        pRect->top = rWriter.GetCursorY();
        const nw4r::ut::Rect& rRect = *pRect;
        pRect->bottom = rRect.top + rWriter.GetFontHeight();
        pRect->Normalize();
        return OPERATION_NO_CHAR_SPACE;
    }
    }

    return OPERATION_DEFAULT;
}

template <typename T>
TagProcessorBase<T>::TagProcessorBase() { }

template <typename T>
TagProcessorBase<T>::~TagProcessorBase() { }

template <typename T>
void TagProcessorBase<T>::saveEnv(ContextType* pCtx) {}

template <typename T>
void TagProcessorBase<T>::restoreEnv(ContextType* pCtx) {}

template TagProcessorBase<char>::TagProcessorBase();
template TagProcessorBase<char>::~TagProcessorBase();
template TagProcessorBase<char>::Operation TagProcessorBase<char>::Process(u16, ContextType*);
template TagProcessorBase<char>::Operation TagProcessorBase<char>::CalcRect(nw4r::ut::Rect*, u16, ContextType*);
template void TagProcessorBase<char>::saveEnv(ContextType*);
template void TagProcessorBase<char>::restoreEnv(ContextType*);

} // namespace ms
