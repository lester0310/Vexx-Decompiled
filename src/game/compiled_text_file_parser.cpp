// CCompiledTextFileParser (0x800B9768-0x800BA00C): reads a compiled ("binary") text file part by part. The method names
// and argument types are from the PS2 release. The first two functions are the end of CPlainTextFileParser.
#include "game/text_file_parser.hpp"

void CPlainTextFileParser::SavePosition() {
    CPosition& position = saved;
    position.line = file->line;
    position.offset = file->GetPosition();
}

void CPlainTextFileParser::RestorePosition() {
    const CPosition& position = saved;
    file->Skip(position.offset - file->GetPosition());
    file->line = position.line;
}

CCompiledTextFileParser::CCompiledTextFileParser() {
    Reset();
    savedPart = 0;
}

CCompiledTextFileParser::~CCompiledTextFileParser() {
    Close();
}

void CCompiledTextFileParser::Close() {
    Reset();
}

int CCompiledTextFileParser::OpenStream(const void* stream, int length) {
    data = stream;
    if (stream)
        dataLength = length;
    else
        dataLength = 0;
    text = lbl_80267474;
    return IsReady();
}

int CCompiledTextFileParser::IsReady() const {
    return data && dataLength;
}

int CCompiledTextFileParser::IsDone() const {
    return !HasStream() || !dataLength || (started && !part.field4);
}

int CCompiledTextFileParser::Indentation() const {
    return part.indentation;
}

int CCompiledTextFileParser::FileIndentation() const {
    return 0;
}

const char* CCompiledTextFileParser::Name() const {
    if (!IsDone())
        return part.name;
    return lbl_80267474;
}

int CCompiledTextFileParser::Count() const {
    return part.count;
}

const char* CCompiledTextFileParser::Value() const {
    return part.value ? part.value : lbl_80267474;
}

int CCompiledTextFileParser::operator==(const char* other) const {
    return x_stricmp(other, Name()) == 0;
}

int CCompiledTextFileParser::operator!=(const char* other) const {
    return !(*this == other);
}

int CCompiledTextFileParser::HasValue(const char* other) const {
    return Value() && x_stricmp(other, Value()) == 0;
}

const char* CCompiledTextFileParser::RawData() const {
    return static_cast<const char*>(part.following);
}

int CCompiledTextFileParser::RawDataLength() const {
    return part.field8;
}

const char* CCompiledTextFileParser::SectionData() const {
    return static_cast<const char*>(part.following);
}

int CCompiledTextFileParser::SectionDataLength() const {
    return part.field8;
}

int CCompiledTextFileParser::Get(double* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(float* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(int* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(short* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(signed char* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(unsigned short* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(unsigned char* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(x_std::string* value) const {
    return part.Get(*value);
}

int CCompiledTextFileParser::GetBoolean(int* value) const {
    return part.GetBoolean(*value);
}

int CCompiledTextFileParser::GetBoolean(unsigned char* value) const {
    int boolean;
    int found = part.GetBoolean(boolean);
    if (found)
        *value = boolean;
    return found;
}

int CCompiledTextFileParser::GetInteger(int* value) const {
    return part.GetInteger(*value, 0);
}

int CCompiledTextFileParser::GetNext(vector2* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(vector3* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(vector4* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(quaternion* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(double* value) {
    return 0;
}

int CCompiledTextFileParser::GetNext(float* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(int* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(short* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(signed char* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(unsigned short* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(unsigned char* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(x_std::string* value) {
    return part.GetNext(*value, index);
}

int CCompiledTextFileParser::FloatIsNext() {
    return 0;
}

int CCompiledTextFileParser::IntegerIsNext() {
    return 0;
}

void CCompiledTextFileParser::SavePosition() {
    savedPart = part.data;
}

void CCompiledTextFileParser::RestorePosition() {
    part.Open(savedPart);
}
