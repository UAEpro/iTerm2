//
//  iTermMutableAttributedStringBuilder.h
//  iTerm2
//
//  Created by George Nachman on 7/13/16.
//
//

#import <Foundation/Foundation.h>

#define ENABLE_TEXT_DRAWING_FAST_PATH 1

// NSvalue with range of columns
extern NSString *const iTermSourceColumnsAttribute;

// NSData mapping character index to source cell. Only for NSAttributedString, not for cheap strings.
extern NSString *const iTermSourceCellIndexAttribute;

// NSData mapping character index to destination cell. Only for NSAttributedString, not for cheap strings.
extern NSString *const iTermDrawInCellIndexAttribute;

@protocol iTermAttributedString<NSObject>
@property (readonly) NSUInteger length;
- (void)addAttribute:(NSString *)name value:(id)value;
- (void)beginEditing;
- (void)endEditing;
- (void)appendAttributedString:(NSAttributedString *)attrString;
- (NSRange)sourceColumnRange;
@end

// Characters in scripts that require contextual shaping (e.g., Arabic) must always
// go through the CoreText path to get proper glyph selection based on position in a word.
static inline BOOL iTermCharacterRequiresContextualShaping(unichar code) {
    // Arabic: U+0600-U+06FF
    if (code >= 0x0600 && code <= 0x06FF) return YES;
    // Arabic Supplement: U+0750-U+077F
    if (code >= 0x0750 && code <= 0x077F) return YES;
    // Arabic Extended-B: U+0870-U+089F
    if (code >= 0x0870 && code <= 0x089F) return YES;
    // Arabic Extended-A: U+08A0-U+08FF
    if (code >= 0x08A0 && code <= 0x08FF) return YES;
    // Arabic Presentation Forms-A: U+FB50-U+FDFF
    if (code >= 0xFB50 && code <= 0xFDFF) return YES;
    // Arabic Presentation Forms-B: U+FE70-U+FEFF
    if (code >= 0xFE70 && code <= 0xFEFF) return YES;
    // Hebrew: U+0590-U+05FF (combining marks need shaping context)
    if (code >= 0x0590 && code <= 0x05FF) return YES;
    // Syriac: U+0700-U+074F
    if (code >= 0x0700 && code <= 0x074F) return YES;
    // Thaana: U+0780-U+07BF
    if (code >= 0x0780 && code <= 0x07BF) return YES;
    // NKo: U+07C0-U+07FF
    if (code >= 0x07C0 && code <= 0x07FF) return YES;
    return NO;
}

// We don't render these characters with CoreText, so they will never get ligatures. This allows
// much better rendering performance because CoreText is very slow compared to Core Graphics.
static inline BOOL iTermCharacterSupportsFastPath(unichar code, BOOL asciiLigaturesAvailable) {
    if (iTermCharacterRequiresContextualShaping(code)) {
        return NO;
    }
    if (asciiLigaturesAvailable) {
        return isalpha(code) || isnumber(code) || code == ' ';
    } else {
        return isascii(code);
    }
}

@interface iTermMutableAttributedStringBuilder : NSObject

// Either a NSMutableAttributedString or an iTermCheapAttributedString
@property(nonatomic, readonly) id attributedString;

// The attributes to apply to all future characters
@property(nonatomic, copy) NSDictionary *attributes;
@property(nonatomic, readonly) NSInteger length;
@property(nonatomic, assign) BOOL asciiLigaturesAvailable;
@property(nonatomic, assign) BOOL zippy;
@property(nonatomic) NSInteger endColumn;
@property(nonatomic) NSInteger startColumn;
@property(nonatomic) BOOL hasBidi;

- (void)appendString:(NSString *)string rtl:(BOOL)rtl sourceCell:(int)sourceCell drawInCell:(int)drawInCell;
- (void)appendCharacter:(unichar)code rtl:(BOOL)rtl sourceCell:(int)sourceCell drawInCell:(int)drawInCell;
- (void)disableFastPath;
- (void)enableExplicitDirectionControls;

@end

@interface iTermCheapAttributedString : NSObject<iTermAttributedString>
@property (nonatomic, readonly) unichar *characters;
@property (nonatomic, readonly) NSDictionary *attributes;
- (void)addAttribute:(NSString *)name value:(id)value;
- (iTermCheapAttributedString *)copyWithAttributes:(NSDictionary *)attributes;
@end

@interface NSMutableAttributedString(iTermMutableAttributedStringBuilder) <iTermAttributedString>
// Adds the attribute across the whole length of the string. For compat with
// how iTermCheapAttributedString works.
- (void)addAttribute:(NSString *)name value:(id)value;
@end

