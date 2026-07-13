/*--------------------------------------------------------------------------*\

    Filename       : Congruence.c
    Description    : implementation of congruence functions
  ------------------
    Date           : 2020-08-28
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#include "Congruence.h"
#include "Utils.h"

void CalculateImageCongruence2(CongruenceData_t* pCongruenceData)
{
    uint32_t Yi, Xi;
    uint32_t columnCongruence, rowCongruence;
    uint32_t imageCongruence = 0;
    const int16_t *pBaseline, *pTarget;

    // If baseline image is valid
    if (pCongruenceData->pBaselineImage != NULL)
    {
        pBaseline = pCongruenceData->pBaselineImage;
        pTarget = pCongruenceData->pTargetImage;

        if (pCongruenceData->calculateColumns)
        {
            for (Yi = 0; Yi < pCongruenceData->numColumns; Yi++, ++pBaseline, ++pTarget)
            {
                int32_t d0 = (int32_t) *(pTarget)-(int32_t) *(pBaseline);
                columnCongruence = 0;

                for (Xi = 0; Xi < (pCongruenceData->numRows - 1U); Xi++, ++pBaseline, ++pTarget)
                {
                    int32_t d1 = (int32_t) *(pTarget + 1) - (int32_t) *(pBaseline + 1);
                    columnCongruence += Abs32(d1 - d0);
                    d0 = d1;
                }

                if (pCongruenceData->pColumnCongruences != NULL)
                    pCongruenceData->pColumnCongruences[Yi] = columnCongruence;

                imageCongruence += columnCongruence;
            }
        }

        if (pCongruenceData->calculateRows)
        {
            for (Xi = 0; Xi < pCongruenceData->numRows; Xi++)
            {
                pBaseline = pCongruenceData->pBaselineImage + Xi;
                pTarget = pCongruenceData->pTargetImage + Xi;

                int32_t d0 = (int32_t) *(pTarget)-(int32_t) *(pBaseline);
                rowCongruence = 0;

                for (Yi = 0; Yi < (pCongruenceData->numColumns - 1U); Yi++, pBaseline += pCongruenceData->numRows, pTarget += pCongruenceData->numRows)
                {
                    int32_t d1 = (int32_t) *(pTarget + pCongruenceData->numRows) - (int32_t) *(pBaseline + pCongruenceData->numRows);
                    rowCongruence += Abs32(d1 - d0);
                    d0 = d1;
                }

                if (pCongruenceData->pRowCongruences != NULL)
                    pCongruenceData->pRowCongruences[Xi] = rowCongruence;

                imageCongruence += rowCongruence;
            }
        }

        pCongruenceData->imageCongruence = imageCongruence;
    }
    else    // If baseline set is not valid. Assume baseline value is 0
    {
        pTarget = pCongruenceData->pTargetImage;

        if (pCongruenceData->calculateColumns)
        {
            for (Yi = 0; Yi < pCongruenceData->numColumns; Yi++, ++pTarget)
            {
                columnCongruence = 0;

                for (Xi = 0; Xi < (pCongruenceData->numRows - 1U); Xi++, ++pTarget)
                {
                    int32_t diff = (int32_t) *(pTarget)-(int32_t) *(pTarget + 1);
                    columnCongruence += Abs32(diff);
                }

                if (pCongruenceData->pColumnCongruences != NULL)
                    pCongruenceData->pColumnCongruences[Yi] = columnCongruence;

                imageCongruence += columnCongruence;
            }
        }
        
        if (pCongruenceData->calculateRows)
        {
            for (Xi = 0; Xi < pCongruenceData->numRows; Xi++)
            {
                pTarget = pCongruenceData->pTargetImage + Xi;
                rowCongruence = 0;

                for (Yi = 0; Yi < (pCongruenceData->numColumns - 1U); Yi++, pTarget += pCongruenceData->numRows)
                {
                    int32_t diff = (int32_t) *(pTarget)-(int32_t) *(pTarget + pCongruenceData->numRows);
                    rowCongruence += Abs32(diff);
                }

                if (pCongruenceData->pRowCongruences != NULL)
                    pCongruenceData->pRowCongruences[Xi] = rowCongruence;

                imageCongruence += rowCongruence;
            }
        }

        pCongruenceData->imageCongruence = imageCongruence;
    }
}
