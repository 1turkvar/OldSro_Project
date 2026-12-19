#pragma once
class CCompoundObj;
class CRTSocket;

namespace CyclePose
{
    // Borrowed for this draw only. 1 = accepted, 0 = unsupported, -1 = residual too large.
    int Sample(CCompoundObj* owner, CRTSocket* const* sockets, unsigned count,
               const unsigned short* indices, unsigned length, const float* reference,
               float* first, float* last, float& time);
}
