/**
 * @file    mh2030a_spi.c
 * @brief   SPI and I2S peripheral driver implementation for MH2030A series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 */

#include "mh2030a_spi.h"
#include "mh2030a_rcc.h"

#define SPI_DATA_BITS_MIN        (4U)
#define SPI_DATA_BITS_MAX        (16U)
#define SPI_DEFAULT_DATA_BITS    (8U)
#define SPI_DEFAULT_CRC_POLY     (7U)
#define I2S_DEFAULT_AUDIO_FREQ   (44100UL)
#define I2S_MCLK_FRAME_DIV       (256UL)
#define I2S_NOMCLK_FRAME_DIV     (32UL)
#define I2S_STD_PCM_REG_VAL      (3U)
#define I2S_DATLEN_24B_REG_VAL   (1U)
#define I2S_DATLEN_32B_REG_VAL   (2U)

void spi_deinit(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));

    if (spi == SPI1) {
        rcc_apb2_reset_enable(RCC_APB2_SPI1);
        rcc_apb2_reset_disable(RCC_APB2_SPI1);
    } else if (spi == SPI2) {
        rcc_apb1_reset_enable(RCC_APB1_SPI2);
        rcc_apb1_reset_disable(RCC_APB1_SPI2);
    }
}

void spi_cfg_default(spi_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->dir       = SPI_DIR_2LINES_FULL_DUPLEX;
    cfg->role      = SPI_ROLE_MASTER;
    cfg->data_bits = SPI_DEFAULT_DATA_BITS;
    cfg->cpol      = SPI_CPOL_LOW;
    cfg->cpha      = SPI_CPHA_1EDGE;
    cfg->nss       = SPI_NSS_SOFT;
    cfg->baud_div  = SPI_BAUD_DIV8;
    cfg->bit_order = SPI_BIT_ORDER_MSB;
    cfg->crc_poly  = SPI_DEFAULT_CRC_POLY;
}

void spi_init(spi_reg_t *spi, const spi_cfg_t *cfg)
{
    uint16_t cr1 = 0U;
    uint16_t ds;

    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(cfg != NULL);

    if ((spi == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(SPI_DIR_VALID(cfg->dir));
    MH_ASSERT(SPI_ROLE_VALID(cfg->role));
    MH_ASSERT(SPI_DATA_BITS_VALID(cfg->data_bits));
    MH_ASSERT(SPI_CPOL_VALID(cfg->cpol));
    MH_ASSERT(SPI_CPHA_VALID(cfg->cpha));
    MH_ASSERT(SPI_NSS_VALID(cfg->nss));
    MH_ASSERT(SPI_BAUD_DIV_VALID(cfg->baud_div));
    MH_ASSERT(SPI_BIT_ORDER_VALID(cfg->bit_order));

    spi->cr1 &= (uint16_t)~SPI_CR1_SPE_MASK;
    spi->i2scfgr &= (uint16_t)~SPI_I2SCFGR_I2SMOD_MASK;

    switch (cfg->dir) {
    case SPI_DIR_2LINES_RX_ONLY:
        cr1 |= SPI_CR1_RXONLY_MASK;
        break;
    case SPI_DIR_1LINE_RX:
        cr1 |= SPI_CR1_BIDIMODE_MASK;
        break;
    case SPI_DIR_1LINE_TX:
        cr1 |= (SPI_CR1_BIDIMODE_MASK | SPI_CR1_BIDIOE_MASK);
        break;
    case SPI_DIR_2LINES_FULL_DUPLEX:
    default:
        break;
    }

    if (cfg->role == SPI_ROLE_MASTER) {
        cr1 |= (SPI_CR1_MSTR_MASK | SPI_CR1_SSI_MASK);
    }
    if (cfg->cpol == SPI_CPOL_HIGH) {
        cr1 |= SPI_CR1_CPOL_MASK;
    }
    if (cfg->cpha == SPI_CPHA_2EDGE) {
        cr1 |= SPI_CR1_CPHA_MASK;
    }
    if (cfg->nss == SPI_NSS_SOFT) {
        cr1 |= SPI_CR1_SSM_MASK;
    }
    if (cfg->bit_order == SPI_BIT_ORDER_LSB) {
        cr1 |= SPI_CR1_LSBFIRST_MASK;
    }
    cr1 |= (uint16_t)MH_FIELD_PREP(SPI_CR1_BR_MASK, SPI_CR1_BR_POS, cfg->baud_div);

    spi->cr1   = cr1;
    spi->crcpr = cfg->crc_poly;

    ds = (cfg->data_bits < SPI_DATA_BITS_MIN)
             ? (uint16_t)(SPI_DATA_BITS_MIN - 1U)
             : ((cfg->data_bits > SPI_DATA_BITS_MAX) ? (uint16_t)(SPI_DATA_BITS_MAX - 1U)
                                                     : (uint16_t)(cfg->data_bits - 1U));
    spi->cr2 = (uint16_t)((spi->cr2 & (uint16_t)~SPI_CR2_DS_MASK) |
                          (uint16_t)MH_FIELD_PREP(SPI_CR2_DS_MASK, SPI_CR2_DS_POS, ds));
}

void spi_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr1 |= SPI_CR1_SPE_MASK;
}

void spi_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr1 &= (uint16_t)~SPI_CR1_SPE_MASK;
}

void spi_rx_fifo_threshold_set(spi_reg_t *spi, spi_rx_fifo_th_t threshold)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_RX_FIFO_TH_VALID(threshold));

    if (threshold == SPI_RX_FIFO_QUARTER) {
        spi->cr2 |= SPI_CR2_FRXTH_MASK;
    } else {
        spi->cr2 &= (uint16_t)~SPI_CR2_FRXTH_MASK;
    }
}

void spi_nss_internal_set(spi_reg_t *spi, bool high)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));

    if (high) {
        spi->cr1 |= SPI_CR1_SSI_MASK;
    } else {
        spi->cr1 &= (uint16_t)~SPI_CR1_SSI_MASK;
    }
}

void spi_ssoe_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 |= SPI_CR2_SSOE_MASK;
}

void spi_ssoe_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 &= (uint16_t)~SPI_CR2_SSOE_MASK;
}

void spi_data_send8(spi_reg_t *spi, uint8_t data)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    *(__IO uint8_t *)&spi->dr = data;
}

uint8_t spi_data_recv8(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return *(__I uint8_t *)&spi->dr;
}

void spi_data_send16(spi_reg_t *spi, uint16_t data)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->dr = data;
}

uint16_t spi_data_recv16(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return spi->dr;
}

void spi_dma_enable(spi_reg_t *spi, spi_dma_mask_t dma_req)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 |= (uint16_t)dma_req;
}

void spi_dma_disable(spi_reg_t *spi, spi_dma_mask_t dma_req)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 &= (uint16_t)~dma_req;
}

void spi_it_enable(spi_reg_t *spi, spi_it_mask_t it_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 |= (uint16_t)it_mask;
}

void spi_it_disable(spi_reg_t *spi, spi_it_mask_t it_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 &= (uint16_t)~it_mask;
}

bool spi_flag_get(const spi_reg_t *spi, spi_flag_mask_t flag)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (((uint32_t)spi->sr & flag) != 0UL);
}

bool spi_it_flag_get(const spi_reg_t *spi, spi_it_mask_t it_flag)
{
    uint16_t sr;
    uint16_t cr2;

    MH_ASSERT(SPI_INSTANCE_VALID(spi));

    sr  = spi->sr;
    cr2 = spi->cr2;

    if (((it_flag & SPI_IT_RXNE) != 0UL) && ((sr & SPI_SR_RXNE_MASK) != 0U) &&
        ((cr2 & SPI_CR2_RXNEIE_MASK) != 0U)) {
        return true;
    }
    if (((it_flag & SPI_IT_TXE) != 0UL) && ((sr & SPI_SR_TXE_MASK) != 0U) &&
        ((cr2 & SPI_CR2_TXEIE_MASK) != 0U)) {
        return true;
    }
    if (((it_flag & SPI_IT_ERR) != 0UL) &&
        ((sr & (SPI_SR_OVR_MASK | SPI_SR_MODF_MASK | SPI_SR_UDR_MASK | SPI_SR_FRE_MASK)) != 0U) &&
        ((cr2 & SPI_CR2_ERRIE_MASK) != 0U)) {
        return true;
    }

    return false;
}

void i2s_cfg_default(i2s_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->mode        = I2S_MODE_MASTER_TX;
    cfg->standard    = I2S_STD_PHILIPS;
    cfg->data_format = I2S_DATA_16B;
    cfg->mclk_output = false;
    cfg->audio_freq  = I2S_DEFAULT_AUDIO_FREQ;
    cfg->cpol        = SPI_CPOL_LOW;
}

void i2s_init(spi_reg_t *spi, const i2s_cfg_t *cfg)
{
    rcc_clocks_t clocks;
    uint16_t     i2scfgr = SPI_I2SCFGR_I2SMOD_MASK;
    uint16_t     i2sdiv  = SPI_I2SPR_DIV_MIN;
    uint16_t     i2sodd  = 0U;
    uint32_t     packet_len;
    uint32_t     tmp;

    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(cfg != NULL);

    if ((spi == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(I2S_MODE_VALID(cfg->mode));
    MH_ASSERT(I2S_STD_VALID(cfg->standard));
    MH_ASSERT(I2S_DATA_FMT_VALID(cfg->data_format));
    MH_ASSERT(SPI_CPOL_VALID(cfg->cpol));

    spi->i2scfgr = 0U;
    spi->i2spr   = SPI_I2SPR_RESET_VAL;

    packet_len = (cfg->data_format == I2S_DATA_16B) ? 1U : 2U;

    if (cfg->audio_freq > 0UL) {
        rcc_clocks_get(&clocks);
        if (cfg->mclk_output) {
            tmp = (((clocks.sysclk / I2S_MCLK_FRAME_DIV) * 10UL) / cfg->audio_freq) + 5UL;
        } else {
            tmp = (((clocks.sysclk / (I2S_NOMCLK_FRAME_DIV * packet_len)) * 10UL) /
                   cfg->audio_freq) +
                  5UL;
        }
        tmp /= 10UL;
        i2sodd = (uint16_t)(tmp & 1UL);
        i2sdiv = (uint16_t)((tmp - i2sodd) / 2UL);
        if ((i2sdiv < SPI_I2SPR_DIV_MIN) || (i2sdiv > SPI_I2SPR_DIV_MAX)) {
            i2sdiv = SPI_I2SPR_DIV_MIN;
            i2sodd = 0U;
        }
    }

    spi->i2spr = (uint16_t)((i2sdiv & SPI_I2SPR_I2SDIV_MASK) |
                            (uint16_t)MH_FIELD_PREP(SPI_I2SPR_ODD_MASK, SPI_I2SPR_ODD_POS, i2sodd) |
                            (cfg->mclk_output ? SPI_I2SPR_MCKOE_MASK : 0U));

    i2scfgr |= (uint16_t)MH_FIELD_PREP(SPI_I2SCFGR_I2SCFG_MASK, SPI_I2SCFGR_I2SCFG_POS, cfg->mode);
    if (cfg->standard == I2S_STD_PCM_LONG) {
        i2scfgr |= (uint16_t)(MH_FIELD_PREP(SPI_I2SCFGR_I2SSTD_MASK, SPI_I2SCFGR_I2SSTD_POS,
                                            I2S_STD_PCM_REG_VAL) |
                              SPI_I2SCFGR_PCMSYNC_MASK);
    } else {
        i2scfgr |= (uint16_t)MH_FIELD_PREP(SPI_I2SCFGR_I2SSTD_MASK, SPI_I2SCFGR_I2SSTD_POS,
                                           cfg->standard);
    }

    switch (cfg->data_format) {
    case I2S_DATA_16B_EXTENDED:
        i2scfgr |= SPI_I2SCFGR_CHLEN_MASK;
        break;
    case I2S_DATA_24B:
        i2scfgr |= (uint16_t)(MH_FIELD_PREP(SPI_I2SCFGR_DATLEN_MASK, SPI_I2SCFGR_DATLEN_POS,
                                            I2S_DATLEN_24B_REG_VAL) |
                              SPI_I2SCFGR_CHLEN_MASK);
        break;
    case I2S_DATA_32B:
        i2scfgr |= (uint16_t)(MH_FIELD_PREP(SPI_I2SCFGR_DATLEN_MASK, SPI_I2SCFGR_DATLEN_POS,
                                            I2S_DATLEN_32B_REG_VAL) |
                              SPI_I2SCFGR_CHLEN_MASK);
        break;
    case I2S_DATA_16B:
    default:
        break;
    }

    if (cfg->cpol == SPI_CPOL_HIGH) {
        i2scfgr |= SPI_I2SCFGR_CKPOL_MASK;
    }

    spi->i2scfgr = i2scfgr;
}

void i2s_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->i2scfgr |= SPI_I2SCFGR_I2SE_MASK;
}

void i2s_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->i2scfgr &= (uint16_t)~SPI_I2SCFGR_I2SE_MASK;
}

void spi_data_bits_set(spi_reg_t *spi, uint8_t bits)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_DATA_BITS_VALID(bits));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    MH_REG_MOD(spi->cr2, SPI_CR2_DS_MASK,
               MH_FIELD_PREP(SPI_CR2_DS_MASK, SPI_CR2_DS_POS, bits - 1U));
}

void spi_single_wire_direction_set(spi_reg_t *spi, spi_single_wire_dir_t direction)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_SINGLE_WIRE_DIR_VALID(direction));
    MH_ASSERT((spi->cr1 & SPI_CR1_BIDIMODE_MASK) != 0U);
    MH_REG_MOD(spi->cr1, SPI_CR1_BIDIOE_MASK,
               direction == SPI_SINGLE_WIRE_TX ? SPI_CR1_BIDIOE_MASK : 0U);
}

void spi_dma_last_transfer_set(spi_reg_t *spi, spi_dma_odd_mask_t odd_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_DMA_ODD_MASK_VALID(odd_mask));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    MH_REG_MOD(spi->cr2, SPI_DMA_ODD_RX | SPI_DMA_ODD_TX, odd_mask);
}

spi_fifo_level_t spi_rx_fifo_level_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (spi_fifo_level_t)MH_FIELD_GET(SPI_SR_FRLVL_MASK, SPI_SR_FRLVL_POS, spi->sr);
}

spi_fifo_level_t spi_tx_fifo_level_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (spi_fifo_level_t)MH_FIELD_GET(SPI_SR_FTLVL_MASK, SPI_SR_FTLVL_POS, spi->sr);
}

void spi_ti_mode_set(spi_reg_t *spi, bool enable)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    MH_REG_MOD(spi->cr2, SPI_CR2_FRF_MASK,
               enable ? SPI_CR2_FRF_MASK : 0U);
}

void spi_nss_pulse_set(spi_reg_t *spi, bool enable)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    MH_REG_MOD(spi->cr2, SPI_CR2_NSSP_MASK,
               enable ? SPI_CR2_NSSP_MASK : 0U);
}

void spi_crc_enable_set(spi_reg_t *spi, bool enable)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    MH_REG_MOD(spi->cr1, SPI_CR1_CRCEN_MASK,
               enable ? SPI_CR1_CRCEN_MASK : 0U);
}

void spi_crc_length_set(spi_reg_t *spi, spi_crc_length_t length)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_CRC_LENGTH_VALID(length));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    MH_REG_MOD(spi->cr1, SPI_CR1_CRCL_MASK,
               length == SPI_CRC_16BIT ? SPI_CR1_CRCL_MASK : 0U);
}

void spi_crc_transmit(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_CRCEN_MASK) != 0U);
    spi->cr1 |= SPI_CR1_CRCNEXT_MASK;
}

void spi_crc_error_clear(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    /* CRCERR is the only software-writable status bit. */
    spi->sr = 0U;
}

uint16_t spi_crc_rx_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return spi->rxcrcr;
}

uint16_t spi_crc_tx_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return spi->txcrcr;
}

uint16_t spi_crc_polynomial_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return spi->crcpr;
}
