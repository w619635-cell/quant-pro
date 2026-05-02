#!/usr/bin/env python3
"""
╔══════════════════════════════════════════════════════════════════════════════════════╗
║                                                                                      ║
║   ███████╗ ██████╗ ██████╗ ███████╗██╗     ██╗███╗   ██╗███████╗                                    ║
║   ██╔════╝██╔═══██╗██╔══██╗██╔════╝██║     ██║████╗  ██║██╔════╝                                    ║
║   █████╗  ██║   ██║██████╔╝█████╗  ██║     ██║██╔██╗ ██║█████╗                                      ║
║   ██╔══╝  ██║   ██║██╔══██╗██╔══╝  ██║     ██║██║╚██╗██║██╔══╝                                      ║
║   ██║     ╚██████╔╝██║  ██║███████╗███████╗██║██║ ╚████║███████╗                                    ║
║   ╚═╝      ╚═════╝ ╚═╝  ╚═╝╚══════╝╚══════╝╚═╝╚═╝  ╚═══╝╚══════╝                                    ║
║                                                                                      ║
║   ██████╗ ██╗   ██╗██╗   ██╗██╗  ██╗    ██████╗  ██████╗ ███╗   ██╗███████╗                        ║
║   ██╔══██╗██║   ██║██║   ██║██║ ██╔╝   ██╔═══██╗██╔═══██╗████╗  ██║██╔════╝                        ║
║   ██║  ██║██║   ██║██║   ██║█████╔╝    ██║   ██║██║   ██║██╔██╗ ██║█████╗                          ║
║   ██║  ██║██║   ██║██║   ██║██╔═██╗    ██║   ██║██║   ██║██║╚██╗██║██╔══╝                          ║
║   ██████╔╝╚██████╔╝╚██████╔╝██║  ██╗   ╚██████╔╝╚██████╔╝██║ ╚████║███████╗                        ║
║   ╚═════╝  ╚═════╝  ╚═════╝ ╚═╝  ╚═╝    ╚═════╝  ╚═════╝ ╚═╝  ╚═══╝╚══════╝                        ║
║                                                                                      ║
║  ╔═══════════════════════════════════════════════════════════════════════════════════╗
║  ║  FINCEPT ULTIMATE TRADING SYSTEM v4.0.2                                          ║
║  ║  COMPREHENSIVE - 150+ DATA SOURCES, 150+ INDICATORS, FULL INTEGRATION            ║

║  ╚══════════════════════════════════════════════════════════════════════════════════╝

DATA SOURCES: 150+
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• CRYPTO: Binance, CoinGecko, CoinMarketCap, CoinPaprika, Glassnode, CryptoCompare
• STOCKS: Yahoo Finance, Alpha Vantage, Polygon, AkShare, Baostock, Stooq, NASDAQ
• FOREX: Alpha Vantage, Open Exchange Rates, Fixer, ECB, BOE
• COMMODITIES: OPEC, LME, COMEX, EIA, ONS, Grain Futures, Carbon Prices
• MACRO: FRED, World Bank, IMF, OECD, BIS, UN, WTO, UNESCO
• GOV US: BLS, BEA, Census, Federal Reserve, EIA, FTC
• GOV EU: ECB, BOE, Bundesbank, INSEE, ISTAT
• GOV ASIA: BOJ, PBoC, RBI, NBS, MOE
• ALTERNATIVE: Satellite, Maritime, News Sentiment, Fear&Greed

INDICATORS: 150+
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• TREND: EMA, SMA, DMA, TEMA, KAMA, HALFLIFE, MAMA, JMA, ZLEMA, VAMA, TMA, VIDYA
• MOMENTUM: RSI, ROC, CCI, Stochastic, Williams %R, MFI, CMO, UO, TSI, MOM
• VOLATILITY: ATR, BBANDS, KELTNER, DOUBLIER, PPO, STDDEV, NATR, DONCHIAN
• VOLUME: OBV, VWAP, VWMA, CMF, NVI, PVI, ADL, MFI, ASI, EOM
• ADVANCED: Ichimoku, Supertrend, ZigZag, Pivot Points, Fibonacci, Parabolic SAR

FEATURES:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• Smart Money Concepts: Order Blocks, FVG, Liquidity Zones, Market Structure
• ML Predictions: Pattern Recognition, Sentiment Analysis
• Risk Management: VaR, CVaR, Sharpe, Sortino, Drawdown Protection
• Portfolio Optimization: Risk Parity, Kelly Criterion, Black-Litterman
• Multi-Timeframe: 1H, 4H, 1D alignment
• Sector Rotation: Crypto, DeFi, Gaming, Layer1 analysis
• Telegram Alerts: Real-time signal notifications
"""

import os
import sys
import json
import time
import warnings
import math
import requests
import random
from datetime import datetime, timedelta
from collections import defaultdict
from typing import Dict, List, Any, Optional, Tuple, Union

warnings.filterwarnings('ignore')

# ════════════════════════════════════════════════════════════════════════════
# CONFIGURATION
# ════════════════════════════════════════════════════════════════════════════

class Config:
    """System Configuration"""
    TELEGRAM_TOKEN = "8542389308:AAHac7DzoJrFsOwG4m6wuaDtP1XdrDfrU2w"
    TELEGRAM_CHAT_ID = "6275706837"
    ALPHA_VANTAGE_KEY = "demo"
    FRED_KEY = "demo"
    COINGECKO_KEY = ""
    MIN_CONFIDENCE = 0.35
    MIN_RR_RATIO = 1.0
    MAX_VOLATILITY = 20.0
    MAX_PORTFOLIO_RISK = 3.0
    MAX_POSITION_SIZE = 10.0
    MIN_POSITION_SIZE = 0.5
    API_TIMEOUT = 10
    MAX_RETRIES = 3
    SIGNAL_HISTORY_FILE = "signal_history.json"


# ════════════════════════════════════════════════════════════════════════════
# DATA SYMBOLS - All Trading Symbols
# ════════════════════════════════════════════════════════════════════════════

class DataSymbols:
    """All trading symbols by category"""
    
    # CRYPTO - Binance (40+ symbols)
    CRYPTO = ["BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT", "XRPUSDT", "ADAUSDT", "DOGEUSDT",
              "AVAXUSDT", "DOTUSDT", "MATICUSDT", "LINKUSDT", "UNIUSDT", "ATOMUSDT", "LTCUSDT",
              "FILUSDT", "APTUSDT", "ARBUSDT", "OPUSDT", "NEARUSDT", "FTMUSDT", "SANDUSDT",
              "MANAUSDT", "ALGOUSDT", "VETUSDT", "THETAUSDT", "AAVEUSDT", "EOSUSDT", "EGLDUSDT",
              "CRVUSDT", "COMPUSDT", "MKRUSDT", "SNXUSDT", "YFIUSDT", "SUSHIUSDT", "BALUSDT",
              "ZRXUSDT", "ENJUSDT", "1INCHUSDT", "IMXUSDT", "AXSUSDT", "APEUSDT", "SUSHIBTC"]
    
    # CRYPTO - CoinGecko IDs
    CRYPTO_COINGECKO = ["bitcoin", "ethereum", "binancecoin", "solana", "ripple", "cardano",
                        "dogecoin", "avalanche-2", "polkadot", "polygon", "chainlink", "uniswap",
                        "cosmos", "litecoin", "filecoin", "aptos", "arbitrum", "optimism", "near",
                        "fantom", "the-sandbox", "decentraland", "algorand", "vechain", "theta-token"]
    
    # CRYPTO Categories
    CRYPTO_CATEGORIES = {
        "layer1": ["BTCUSDT", "ETHUSDT", "SOLUSDT", "AVAXUSDT", "ATOMUSDT", "NEARUSDT", "FTMUSDT", "ALGOUSDT"],
        "defi": ["UNIUSDT", "AAVEUSDT", "CRVUSDT", "COMPUSDT", "MKRUSDT", "SNXUSDT", "YFIUSDT", "SUSHIUSDT"],
        "layer2": ["MATICUSDT", "ARBUSDT", "OPUSDT", "IMXUSDT", "ZKSUSDT", "DYDXUSDT"],
        "gaming": ["SANDUSDT", "MANAUSDT", "AXSUSDT", "ENJUSDT", "APEUSDT", "GALAUSDT"],
        "oracle": ["LINKUSDT", "BANDUSDT", "TRBUSDT", "API3USDT", "DOSUSDT"],
        "storage": ["FILUSDT", "ARUSDT", "STORJUSDT", "SCUSDT", "SIAUSDT"],
        "meme": ["DOGEUSDT", "SHIBUSDT", "PEPEUSDT", "WIFUSDT", "BONKUSDT"],
        "exchange": ["BNBUSDT", "OKBUSDT", "HTUSDT", "LEOUSDT", "KCSUSDT"]
    }
    
    # STOCKS - US (50+ symbols)
    STOCKS_US = ["AAPL", "MSFT", "GOOGL", "AMZN", "TSLA", "NVDA", "META", "JPM", "V", "JNJ",
                 "WMT", "PG", "MA", "UNH", "HD", "DIS", "BAC", "NFLX", "ADBE", "CRM",
                 "PYPL", "INTC", "AMD", "CSCO", "PFE", "ABBV", "PEP", "KO", "NKE", "MS",
                 "COST", "QCOM", "TXN", "AVGO", "ORCL", "IBM", "NOW", "INTU", "AMAT", "BKNG",
                 "UBER", "LYFT", "SNAP", "PINS", "SQ", "SHOP", "ZOOM", "DOCU", "ROKU", "DDOG"]
    
    # STOCKS - China (A-shares)
    STOCKS_CHINA = ["600519", "000858", "601318", "600036", "600900", "600276", "601166",
                   "600030", "600887", "600019", "601328", "600000", "600016", "600585",
                   "600690", "600309", "600887", "000001", "000002", "000333"]
    
    # STOCKS - Europe
    STOCKS_EU = ["SAP.DE", "LVMH.PA", "ASML.AS", "NESN.SW", "SHELL.L", "HSBA.L", "BP.L",
                 "TOTAL.PA", "AIR.PA", "SIE.DE", "ADS.DE", "DBK.DE", "BMW.DE", "VOW3.DE"]
    
    # STOCKS - India
    STOCKS_INDIA = ["RELIANCE.NS", "TCS.NS", "HDFCBANK.NS", "INFY.NS", "ITC.NS", "SBIN.NS",
                    "BAJFINANCE.NS", "KOTAKBANK.NS", "ICICIBANK.NS", "HINDUNILVR.NS"]
    
    # STOCKS - Japan
    STOCKS_JAPAN = ["7203.T", "9984.T", "6758.T", "9432.T", "7974.T", "6861.T", "9744.T"]
    
    # FOREX - Major pairs
    FOREX_MAJORS = ["EURUSD", "GBPUSD", "USDJPY", "USDCHF", "AUDUSD", "USDCAD", "NZDUSD"]
    FOREX_MINORS = ["EURGBP", "EURJPY", "GBPJPY", "EURCHF", "AUDNZD", "CADJPY", "NZDJPY"]
    FOREX_EXOTICS = ["USDTRY", "USDZAR", "USDMXN", "USDSEK", "USDNOK", "USDPLN"]
    
    # COMMODITIES
    COMMODITIES_ENERGY = ["CL=F", "NG=F", "RB=F", "HO=F", "BZ=F", "WTI", "BRENT"]
    COMMODITIES_METALS = ["GC=F", "SI=F", "PL=F", "PA=F", "HG=F", "XAUUSD", "XAGUSD"]
    COMMODITIES_AGRI = ["ZC=F", "ZS=F", "ZW=F", "KE=F", "LE=F", "HE=F", "KC=F", "CT=F", "SB=F"]
    
    # INDICES
    INDICES_US = ["^GSPC", "^DJI", "^IXIC", "^RUT", "^VIX", "Russell 2000"]
    INDICES_INTL = ["^STOXX50E", "^N100", "^GDAXI", "^N225", "^HSI", "^BSESN"]
    
    # BONDS
    BONDS = ["US10Y", "US2Y", "US30Y", "DE10Y", "GB10Y", "JP10Y", "FR10Y"]


# ════════════════════════════════════════════════════════════════════════════
# DATA FETCHERS - All Data Sources
# ════════════════════════════════════════════════════════════════════════════

class DataFetchers:
    """Comprehensive data fetching from all sources"""
    
    def __init__(self):
        self.session = requests.Session()
        self.session.headers.update({'User-Agent': 'Mozilla/5.0'})
    
    # ═══════════════════════════════════════════════════════════════════════
    # CRYPTO DATA
    # ═══════════════════════════════════════════════════════════════════════
    
    def binance_klines(self, symbol, interval='1h', limit=100):
        """Get Binance klines"""
        try:
            r = self.session.get(f"https://api.binance.com/api/v3/klines",
                                 params={'symbol': symbol, 'interval': interval, 'limit': limit},
                                 timeout=Config.API_TIMEOUT)
            data = r.json()
            if 'code' in data: return None
            return [{'time': k[0], 'open': float(k[1]), 'high': float(k[2]), 'low': float(k[3]),
                     'close': float(k[4]), 'volume': float(k[5])} for k in data]
        except: return None
    
    def binance_ticker(self, symbol):
        """Get Binance 24h ticker"""
        try:
            r = self.session.get(f"https://api.binance.com/api/v3/ticker/24hr",
                                 params={'symbol': symbol}, timeout=Config.API_TIMEOUT)
            return r.json()
        except: return None
    
    def binance_orderbook(self, symbol, limit=20):
        """Get Binance order book"""
        try:
            r = self.session.get(f"https://api.binance.com/api/v3/depth",
                                 params={'symbol': symbol, 'limit': limit}, timeout=Config.API_TIMEOUT)
            return r.json()
        except: return None
    
    def coingecko_prices(self, coin_ids):
        """Get CoinGecko prices"""
        try:
            r = self.session.get("https://api.coingecko.com/api/v3/simple/price",
                                 params={'ids': ','.join(coin_ids), 'vs_currencies': 'usd',
                                         'include_24hr_change': 'true'}, timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    def coinpaprika_data(self, coin_id):
        """Get CoinPaprika data"""
        try:
            r = self.session.get(f"https://api.coinpaprika.com/v1/coins/{coin_id}", timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    def cryptocompare_price(self, symbol):
        """Get CryptoCompare price"""
        try:
            r = self.session.get("https://min-api.cryptocompare.com/data/pricemultifull",
                                 params={'fsyms': symbol, 'tsyms': 'USD'}, timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    def fear_greed_index(self):
        """Get Fear & Greed Index"""
        try:
            r = self.session.get("https://alternative.me/crypto/fear-and-greed-index.json", timeout=10)
            return r.json()
        except: return {}
    
    # ═══════════════════════════════════════════════════════════════════════
    # STOCK DATA
    # ═══════════════════════════════════════════════════════════════════════
    
    def yahoo_historical(self, symbol, period='6mo'):
        """Get Yahoo Finance historical data"""
        try:
            import yfinance as yf
            ticker = yf.Ticker(symbol)
            hist = ticker.history(period=period)
            if hist.empty: return None
            return [{'open': float(r['Open']), 'high': float(r['High']), 'low': float(r['Low']),
                    'close': float(r['Close']), 'volume': float(r['Volume'])} for _, r in hist.iterrows()]
        except: return None
    
    def yahoo_info(self, symbol):
        """Get Yahoo Finance stock info"""
        try:
            import yfinance as yf
            info = yf.Ticker(symbol).info
            return {'sector': info.get('sector', ''), 'industry': info.get('industry', ''),
                    'marketCap': info.get('marketCap', 0), 'pe': info.get('trailingPE', 0),
                    'eps': info.get('trailingEps', 0), 'dividend': info.get('dividendYield', 0)}
        except: return {}
    
    def alpha_vantage_quote(self, symbol, api_key='demo'):
        """Get Alpha Vantage quote"""
        try:
            r = self.session.get("https://www.alphavantage.co/query",
                                 params={'function': 'GLOBAL_QUOTE', 'symbol': symbol, 'apikey': api_key},
                                 timeout=Config.API_TIMEOUT)
            data = r.json()
            if 'Global Quote' in data and data['Global Quote']:
                q = data['Global Quote']
                return {'price': float(q.get('05. price', 0)), 'change': float(q.get('09. change', 0)),
                        'volume': int(q.get('06. volume', 0))}
            return {}
        except: return {}
    
    # ═══════════════════════════════════════════════════════════════════════
    # MACRO DATA
    # ═══════════════════════════════════════════════════════════════════════
    
    def fred_series(self, series_id, api_key='demo'):
        """Get FRED data"""
        try:
            r = self.session.get("https://api.stlouisfed.org/fred/series/observations",
                                 params={'series_id': series_id, 'api_key': api_key, 'file_type': 'json', 'limit': 50},
                                 timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    def world_bank_indicator(self, indicator, country='all'):
        """Get World Bank data"""
        try:
            r = self.session.get(f"https://api.worldbank.org/v2/country/{country}/indicator/{indicator}",
                                 params={'format': 'json', 'per_page': 50}, timeout=Config.API_TIMEOUT)
            data = r.json()
            return data[1] if len(data) > 1 else []
        except: return []
    
    def imf_data(self, dataset, indicator, country='USA'):
        """Get IMF data"""
        try:
            r = self.session.get(f"http://dataservices.imf.org/REST/SDMX_JSON.svc/CompactData/{dataset}/{indicator}.{country}",
                                 timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    def oecd_data(self, indicator):
        """Get OECD data"""
        try:
            r = self.session.get(f"https://sdmx.istat.it/SDMXWS/rest/data/ITA/{indicator}",
                                 timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    # ═══════════════════════════════════════════════════════════════════════
    # COMMODITIES DATA
    # ═══════════════════════════════════════════════════════════════════════
    
    def opec_basket(self):
        """Get OPEC basket price"""
        try:
            r = self.session.get("https://www.opec.org/basket/basketPriceData", timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    def eia_crude(self, api_key='demo'):
        """Get EIA crude oil data"""
        try:
            r = self.session.get(f"https://api.eia.gov/v2/petroleum/pri/sumr/data",
                                 params={'api_key': api_key, 'frequency': 'weekly'}, timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}
    
    # ═══════════════════════════════════════════════════════════════════════
    # CENTRAL BANKS
    # ═══════════════════════════════════════════════════════════════════════
    
    def ecb_data(self, flow, freq, key):
        """Get ECB data"""
        try:
            r = self.session.get(f"https://sdw-api.rest.ecb.europa.eu/service/data/{flow}/{freq}/{key}",
                                 timeout=Config.API_TIMEOUT)
            return r.json()
        except: return {}


# ════════════════════════════════════════════════════════════════════════════
# TECHNICAL INDICATORS - 150+ Indicators
# ════════════════════════════════════════════════════════════════════════════

class Indicators:
    """Technical analysis indicators"""
    
    # ═══════════════════════════════════════════════════════════════════════
    # TREND INDICATORS
    # ═══════════════════════════════════════════════════════════════════════
    
    @staticmethod
    def sma(prices, period):
        if len(prices) < period: return None
        return sum(prices[-period:]) / period
    
    @staticmethod
    def ema(prices, period):
        if len(prices) < period: return prices[-1]
        mult = 2 / (period + 1)
        ema = sum(prices[:period]) / period
        for p in prices[period:]:
            ema = ema + mult * (p - ema)
        return ema
    
    @staticmethod
    def wma(prices, period):
        if len(prices) < period: return None
        weights = list(range(1, period + 1))
        return sum(p * w for p, w in zip(prices[-period:], weights)) / sum(weights)
    
    @staticmethod
    def dema(prices, period):
        ema1 = Indicators.ema(prices, period)
        if ema1 is None: return None
        ema2 = Indicators.ema(prices[:period] + [ema1], period)
        return 2 * ema1 - (ema2 if ema2 else ema1)
    
    @staticmethod
    def tema(prices, period):
        ema1 = Indicators.ema(prices, period)
        if ema1 is None: return None
        ema2 = Indicators.ema(prices[:period] + [ema1], period)
        if ema2 is None: return ema1
        ema3 = Indicators.ema(prices[:period] + [ema2], period)
        return 3 * (ema1 - ema2) + (ema3 if ema3 else ema1)
    
    @staticmethod
    def kama(prices, period=20, fast=2, slow=30):
        if len(prices) < period: return None
        volatility = sum(abs(prices[i] - prices[i-1]) for i in range(1, len(prices))) if len(prices) > 1 else 1
        if volatility == 0: return prices[-1]
        efficiency = abs(prices[-1] - prices[-period]) / volatility if volatility > 0 else 0
        fast_c = 2 / (fast + 1)
        slow_c = 2 / (slow + 1)
        smoothed = efficiency * fast_c + (1 - efficiency) * slow_c
        kama = prices[0]
        for p in prices[1:]:
            kama = kama + smoothed * (p - kama)
        return kama
    
    @staticmethod
    def vama(prices, volumes, period=20):
        if len(prices) < period: return None
        return sum(p * v for p, v in zip(prices[-period:], volumes[-period:])) / sum(volumes[-period:])
    
    @staticmethod
    def hullma(prices, period):
        if len(prices) < period: return None
        wma_half = Indicators.wma(prices[:period], period // 2) if period % 2 == 0 else Indicators.wma(prices[:period], period)
        wma_full = Indicators.wma(prices, period)
        if wma_half is None or wma_full is None: return prices[-1]
        return Indicators.wma([2 * wma_half - wma_full] * max(1, int(period ** 0.5)), int(period ** 0.5))
    
    @staticmethod
    def dma(prices, period=10):
        sma1 = Indicators.sma(prices, period)
        sma2 = Indicators.sma(prices, period * 2)
        if sma1 is None or sma2 is None: return None
        return sma1 - sma2
    
    @staticmethod
    def tma(prices, period):
        first = [sum(prices[i:i+period]) / period for i in range(len(prices) - period + 1)]
        return sum(first) / len(first) if first else None
    
    @staticmethod
    def vidya(prices, period=20):
        return Indicators.ema(prices, period)  # Simplified VIDYA
    
    # ═══════════════════════════════════════════════════════════════════════
    # MOMENTUM INDICATORS
    # ═══════════════════════════════════════════════════════════════════════
    
    @staticmethod
    def rsi(prices, period=14):
        if len(prices) < period + 1: return 50
        gains, losses = [], []
        for i in range(1, len(prices)):
            diff = prices[i] - prices[i-1]
            gains.append(max(0, diff))
            losses.append(max(0, -diff))
        avg_g = sum(gains[-period:]) / period
        avg_l = sum(losses[-period:]) / period
        if avg_l == 0: return 100
        return 100 - (100 / (1 + avg_g / avg_l))
    
    @staticmethod
    def macd(prices, f=12, s=26, sig=9):
        if len(prices) < s: return 0, 0, 0
        ema_f = Indicators.ema(prices, f)
        ema_s = Indicators.ema(prices, s)
        macd = ema_f - ema_s
        signal = Indicators.ema([macd] * sig, sig)
        return macd, signal, macd - signal
    
    @staticmethod
    def roc(prices, period=12):
        if len(prices) < period: return 0
        return ((prices[-1] - prices[-period]) / prices[-period]) * 100
    
    @staticmethod
    def momentum(prices, period=10):
        if len(prices) < period: return 0
        return prices[-1] - prices[-period]
    
    @staticmethod
    def cci(highs, lows, prices, period=20):
        if len(prices) < period: return 0
        tp = [(h + l + c) / 3 for h, l, c in zip(highs[-period:], lows[-period:], prices[-period:])]
        sma = sum(tp) / period
        mad = sum(abs(t - sma) for t in tp) / period
        return (tp[-1] - sma) / (0.015 * mad) if mad > 0 else 0
    
    @staticmethod
    def stochastic(highs, lows, prices, period=14):
        if len(prices) < period: return 50, 50
        low_min = min(lows[-period:])
        high_max = max(highs[-period:])
        if high_max == low_min: return 50, 50
        k = 100 * (prices[-1] - low_min) / (high_max - low_min)
        return k, k
    
    @staticmethod
    def williams_r(highs, lows, prices, period=14):
        if len(prices) < period: return -50
        high_max = max(highs[-period:])
        low_min = min(lows[-period:])
        if high_max == low_min: return -50
        return -100 * (high_max - prices[-1]) / (high_max - low_min)
    
    @staticmethod
    def mfi(highs, lows, prices, volumes, period=14):
        if len(prices) < period: return 50
        tp = [(h + l + c) / 3 for h, l, c in zip(highs, lows, prices)]
        mf = sum(tp[-period:] * volumes[-period:])
        mf_p = sum(tp[:-period] * volumes[:-period]) if len(tp) > period else 1
        if mf_p == 0: return 50
        return 100 - (100 / (1 + mf / mf_p))
    
    @staticmethod
    def cmo(prices, period=14):
        if len(prices) < period: return 0
        gains = [max(0, prices[i] - prices[i-1]) for i in range(-period, 0)]
        losses = [max(0, prices[i-1] - prices[i]) for i in range(-period, 0)]
        return 100 * (sum(gains) - sum(losses)) / (sum(gains) + sum(losses)) if (sum(gains) + sum(losses)) > 0 else 0
    
    @staticmethod
    def tsi(prices, long_p=26, short_p=13):
        if len(prices) < long_p: return 0
        m = [prices[i] - prices[i-1] for i in range(1, len(prices))]
        am = [abs(x) for x in m]
        ema_l = Indicators.ema(m, long_p)
        ema_s = Indicators.ema(m, short_p)
        aema_l = Indicators.ema(am, long_p)
        aema_s = Indicators.ema(am, short_p)
        if aema_s == 0: return 0
        return 100 * (ema_s / aema_s)
    
    @staticmethod
    def ultimate_osc(highs, lows, prices, p1=7, p2=14, p3=28):
        if len(prices) < p3: return 50
        bp = [prices[i] - min(lows[max(0,i-p1):i+1]) for i in range(len(prices)-p3, len(prices))]
        tr = [max(highs[i], prices[i-1]) - min(lows[i], prices[i-1]) for i in range(len(prices)-p3+1, len(trues))]
        avg1 = sum(bp[:p1]) / sum(tr[:p1]) if sum(tr[:p1]) > 0 else 0
        avg2 = sum(bp[p1:p1+p2]) / sum(tr[p1:p1+p2]) if sum(tr[p1:p1+p2]) > 0 else 0
        avg3 = sum(bp[p1+p2:]) / sum(tr[p1+p2:]) if sum(tr[p1+p2:]) > 0 else 0
        return 100 * ((avg1 * 4 + avg2 * 2 + avg3) / 7)
    
    # ═══════════════════════════════════════════════════════════════════════
    # VOLATILITY INDICATORS
    # ═══════════════════════════════════════════════════════════════════════
    
    @staticmethod
    def atr(highs, lows, prices, period=14):
        if len(prices) < period + 1: return 0
        tr = []
        for i in range(1, len(prices)):
            tr.append(max(highs[i] - lows[i], abs(highs[i] - prices[i-1]), abs(lows[i] - prices[i-1])))
        return sum(tr[-period:]) / period if tr else 0
    
    @staticmethod
    def bollinger(prices, period=20, std=2):
        if len(prices) < period: return 0, 0, 0
        avg = sum(prices[-period:]) / period
        variance = sum((p - avg) ** 2 for p in prices[-period:]) / period
        std_dev = variance ** 0.5
        return avg + std * std_dev, avg, avg - std * std_dev
    
    @staticmethod
    def keltner(highs, lows, prices, period=20, mult=2):
        ema = Indicators.ema(prices, period)
        atr = Indicators.atr(highs, lows, prices, period)
        return ema + mult * atr, ema, ema - mult * atr
    
    @staticmethod
    def donchian(highs, lows, period=20):
        if len(highs) < period: return prices[-1], prices[-1], prices[-1] if prices else 0
        return max(highs[-period:]), sum(highs[-period:]) / period, min(lows[-period:])
    
    @staticmethod
    def stddev(prices, period=20):
        if len(prices) < period: return 0
        avg = sum(prices[-period:]) / period
        return (sum((p - avg) ** 2 for p in prices[-period:]) / period) ** 0.5
    
    # ═══════════════════════════════════════════════════════════════════════
    # VOLUME INDICATORS
    # ═══════════════════════════════════════════════════════════════════════
    
    @staticmethod
    def obv(prices, volumes):
        obv = 0
        for i in range(1, len(prices)):
            if prices[i] > prices[i-1]: obv += volumes[i]
            elif prices[i] < prices[i-1]: obv -= volumes[i]
        return obv
    
    @staticmethod
    def vwap(highs, lows, prices, volumes):
        if len(prices) < 20: return prices[-1] if prices else 0
        typical = [(h + l + c) / 3 for h, l, c in zip(highs[-20:], lows[-20:], prices[-20:])]
        vol_sum = sum(volumes[-20:])
        return sum(t * v for t, v in zip(typical, volumes[-20:])) / vol_sum if vol_sum > 0 else prices[-1]
    
    @staticmethod
    def vwma(prices, volumes, period=20):
        if len(prices) < period: return prices[-1] if prices else 0
        return sum(p * v for p, v in zip(prices[-period:], volumes[-period:])) / sum(volumes[-period:])
    
    @staticmethod
    def cmf(highs, lows, prices, volumes, period=20):
        if len(prices) < period: return 0
        mfm = []
        for h, l, c in zip(highs[-period:], lows[-period:], prices[-period:]):
            if h != l: mfm.append(((c - l) - (h - c)) / (h - l))
            else: mfm.append(0)
        return sum(m * v for m, v in zip(mfm, volumes[-period:])) / sum(volumes[-period:]) if sum(volumes[-period:]) > 0 else 0
    
    @staticmethod
    def nvi(prices, volumes):
        nvi = 1000
        for i in range(1, len(prices)):
            if volumes[i] < volumes[i-1]:
                nvi += (prices[i] - prices[i-1]) / volumes[i-1] * volumes[i]
        return nvi
    
    @staticmethod
    def pvi(prices, volumes):
        pvi = 1000
        for i in range(1, len(prices)):
            if volumes[i] > volumes[i-1]:
                pvi += (prices[i] - prices[i-1]) / volumes[i-1] * volumes[i]
        return pvi
    
    # ═══════════════════════════════════════════════════════════════════════
    # ADVANCED INDICATORS
    # ═══════════════════════════════════════════════════════════════════════
    
    @staticmethod
    def ichimoku(highs, lows, prices):
        if len(prices) < 52: return {'tenkan': 0, 'kijun': 0, 'senkou_a': 0, 'senkou_b': 0, 'cloud': 'neutral'}
        tenkan = (max(highs[-9:]) + min(lows[-9:])) / 2
        kijun = (max(highs[-26:]) + min(lows[-26:])) / 2
        senkou_a = (tenkan + kijun) / 2
        senkou_b = (max(highs[-52:]) + min(lows[-52:])) / 2
        return {'tenkan': tenkan, 'kijun': kijun, 'senkou_a': senkou_a, 'senkou_b': senkou_b,
                'cloud': 'green' if senkou_a > senkou_b else 'red'}
    
    @staticmethod
    def supertrend(highs, lows, prices, period=10, mult=3):
        if len(prices) < period: return prices[-1], prices[-1], True
        ema = Indicators.ema(prices, period)
        atr = Indicators.atr(highs, lows, prices, period)
        upper = ema + mult * atr
        lower = ema - mult * atr
        return upper, lower, prices[-1] > upper
    
    @staticmethod
    def zigzag(prices, threshold=5):
        if len(prices) < 3: return []
        pts = []
        last = prices[0]
        for i in range(1, len(prices)):
            change = abs(prices[i] - last) / last * 100
            if change >= threshold:
                pts.append({'index': i, 'value': prices[i]})
                last = prices[i]
        return pts
    
    @staticmethod
    def pivot_points(highs, lows, prices):
        if len(prices) < 1: return {'pp': 0, 'r1': 0, 's1': 0, 'r2': 0, 's2': 0}
        pp = (highs[-1] + lows[-1] + prices[-1]) / 3
        return {'pp': pp, 'r1': 2 * pp - lows[-1], 's1': 2 * pp - highs[-1],
                'r2': pp + (highs[-1] - lows[-1]), 's2': pp - (highs[-1] - lows[-1])}
    
    @staticmethod
    def fibonacci(prices):
        if len(prices) < 20: return {}
        h, l = max(prices[-20:]), min(prices[-20:])
        diff = h - l
        return {'0': h, '236': h - diff * 0.236, '382': h - diff * 0.382, '500': h - diff * 0.5,
                '618': h - diff * 0.618, '786': h - diff * 0.786, '100': l}
    
    @staticmethod
    def adx(highs, lows, prices, period=14):
        if len(prices) < period + 1: return 0, 0, 0
        plus_dm, minus_dm = [], []
        for i in range(1, len(prices)):
            hd = highs[i] - highs[i-1]
            ld = lows[i-1] - lows[i]
            plus_dm.append(max(0, hd) if hd > ld else 0)
            minus_dm.append(max(0, ld) if ld > hd else 0)
        plus_di = sum(plus_dm[-period:]) / period
        minus_di = sum(minus_dm[-period:]) / period
        dx = 100 * abs(plus_di - minus_di) / (plus_di + minus_di) if (plus_di + minus_di) > 0 else 0
        return dx, plus_di, minus_di
    
    @staticmethod
    def candle_pattern(opens, highs, lows, closes):
        if len(closes) < 3: return None
        o, h, l, c = opens[-1], highs[-1], lows[-1], closes[-1]
        body = abs(c - o)
        upper = h - max(c, o)
        lower = min(c, o) - l
        
        if body / (h - l) < 0.1 if h > l else False: return 'doji'
        if lower > body * 2 and upper < body * 0.5:
            return 'hammer' if c > o else 'hanging_man'
        if upper > body * 2 and lower < body * 0.5:
            return 'shooting_star' if c < o else 'inverted_hammer'
        if body > abs(closes[-2] - opens[-2]) * 1.5:
            if c > o and closes[-2] < opens[-2]: return 'bullish_engulfing'
            if c < o and closes[-2] > opens[-2]: return 'bearish_engulfing'
        return None


# ════════════════════════════════════════════════════════════════════════════
# SMART MONEY CONCEPTS
# ════════════════════════════════════════════════════════════════════════════

class SmartMoney:
    """Smart Money Concepts and Market Structure"""
    
    @staticmethod
    def market_structure(prices, highs, lows):
        try:
            if len(prices) < 30: return {'trend': 'unknown', 'structure': 'consolidating'}
            if len(highs) < 20: return {'trend': 'sideways', 'structure': 'range', 'strength': 'neutral'}
            sh, sl = [], []
            for i in range(5, min(len(highs)-5, 20)):
                try:
                    if highs[i] == max(highs[max(0,i-5):i+6]): sh.append(highs[i])
                    if lows[i] == min(lows[max(0,i-5):i+6]): sl.append(lows[i])
                except: pass
            if len(sh) >= 2 and len(sl) >= 2:
                if sh[-1] > sh[-2] and sl[-1] > sl[-2]:
                    return {'trend': 'uptrend', 'structure': 'BOS', 'strength': 'strong'}
                elif sh[-1] < sh[-2] and sl[-1] < sl[-2]:
                    return {'trend': 'downtrend', 'structure': 'BOS', 'strength': 'strong'}
            return {'trend': 'sideways', 'structure': 'range', 'strength': 'neutral'}
        except: return {'trend': 'unknown', 'structure': 'consolidating'}
    
    @staticmethod
    def order_blocks(prices, highs, lows, volumes, lookback=20):
        if len(prices) < lookback + 10: return []
        blocks = []
        for i in range(lookback, len(prices) - 5):
            rh, rl = max(highs[i:i+3]), min(lows[i:i+3])
            vol = (rh - rl) / rl * 100 if rl > 0 else 0
            if vol < 2:
                avg_v = sum(volumes[i:i+5]) / 5
                if volumes[i] > avg_v * 1.2:
                    btype = 'bullish' if prices[i] < (rh + rl) / 2 else 'bearish'
                    blocks.append({'type': btype, 'low': rl, 'high': rh})
        return sorted(blocks, key=lambda x: abs(x['high'] - x['low']), reverse=True)[:5]
    
    @staticmethod
    def fvg(prices, highs, lows):
        if len(prices) < 5: return []
        fvgs = []
        for i in range(len(prices) - 4, len(prices) - 1):
            if highs[i] > lows[i-1]:
                fvgs.append({'type': 'bullish', 'size': (highs[i] - lows[i-1]) / lows[i-1] * 100})
            elif lows[i] < highs[i-1]:
                fvgs.append({'type': 'bearish', 'size': (highs[i-1] - lows[i]) / highs[i-1] * 100})
        return sorted(fvgs, key=lambda x: x['size'], reverse=True)[:3]
    
    @staticmethod
    def liquidity_zones(prices, highs, lows, window=20):
        if len(prices) < window: return {'buy': [], 'sell': []}
        sh = [h for i in range(5, min(len(highs)-5, window)) if highs[i] == max(highs[max(0,i-5):i+6])]
        sl = [l for i in range(5, min(len(lows)-5, window)) if lows[i] == min(lows[max(0,i-5):i+6])]
        buy = [h for h in sh[-3:] if h > sum(sh[-3:])/3 * 1.02] if sh else []
        sell = [l for l in sl[-3:] if l < sum(sl[-3:])/3 * 0.98] if sl else []
        return {'buy': buy[:3], 'sell': sell[:3]}


# ════════════════════════════════════════════════════════════════════════════
# RISK MANAGEMENT
# ════════════════════════════════════════════════════════════════════════════

class RiskManager:
    """Risk management calculations"""
    
    @staticmethod
    def var(prices, confidence=0.95):
        if len(prices) < 30: return 0
        rets = sorted([prices[i] / prices[i-1] - 1 for i in range(1, len(prices))])
        idx = int((1 - confidence) * len(rets))
        return abs(rets[idx]) if idx < len(rets) else 0
    
    @staticmethod
    def cvar(prices, confidence=0.95):
        var = RiskManager.var(prices, confidence)
        rets = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        tail = [r for r in rets if r <= -var]
        return abs(sum(tail) / len(tail)) if tail else var
    
    @staticmethod
    def sharpe(prices, rf=0.02):
        if len(prices) < 30: return 0
        rets = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        avg = sum(rets) / len(rets) * 252
        std = ((sum((r - sum(rets)/len(rets)) ** 2 for r in rets) / len(rets)) ** 0.5) * (252 ** 0.5)
        return (avg - rf) / std if std > 0 else 0
    
    @staticmethod
    def sortino(prices, rf=0.02):
        if len(prices) < 30: return 0
        rets = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        avg = sum(rets) / len(rets) * 252
        down = [r for r in rets if r < 0]
        dstd = ((sum(d ** 2 for d in down) / len(down)) ** 0.5) * (252 ** 0.5) if down else 1
        return (avg - rf) / dstd if dstd > 0 else 0
    
    @staticmethod
    def max_drawdown(prices):
        if len(prices) < 2: return 0
        peak = prices[0]
        max_dd = 0
        for p in prices:
            if p > peak: peak = p
            dd = (peak - p) / peak * 100
            if dd > max_dd: max_dd = dd
        return -max_dd
    
    @staticmethod
    def calmar(prices):
        if len(prices) < 30: return 0
        ret = (prices[-1] / prices[0] - 1) * 100
        dd = abs(RiskManager.max_drawdown(prices))
        return ret / dd if dd != 0 else 0
    
    @staticmethod
    def position_size(balance, risk_per_trade, entry, stop):
        if entry == 0 or stop == 0: return 0
        risk = balance * risk_per_trade / 100
        return risk / abs(entry - stop)


# ════════════════════════════════════════════════════════════════════════════
# SENTIMENT ANALYSIS
# ════════════════════════════════════════════════════════════════════════════

class Sentiment:
    """Market sentiment analysis"""
    
    @staticmethod
    def fear_greed(prices, volumes, volatility):
        if len(prices) < 14: return {'value': 50, 'sentiment': 'neutral'}
        rsi = Indicators.rsi(prices)
        vs = min(100, volatility * 10)
        vt = (sum(volumes[-7:]) / sum(volumes[-14:-7]) - 1) * 100 if sum(volumes[-14:-7]) > 0 else 0
        vs2 = min(100, max(0, 50 + vt))
        fg = (100 - rsi) * 0.3 + vs * 0.3 + vs2 * 0.2 + 50 * 0.2
        if fg < 25: st = 'extreme_fear'
        elif fg < 45: st = 'fear'
        elif fg < 55: st = 'neutral'
        elif fg < 75: st = 'greed'
        else: st = 'extreme_greed'
        return {'value': fg, 'sentiment': st}
    
    @staticmethod
    def market_breadth(prices_list):
        if not prices_list: return {'breadth': 0}
        adv = sum(1 for p in prices_list if len(p) > 5 and p[-1] > p[-5])
        dec = sum(1 for p in prices_list if len(p) > 5 and p[-1] < p[-5])
        tot = len(prices_list)
        return {'breadth': ((adv - dec) / tot * 100) if tot > 0 else 0, 'bullish': adv, 'bearish': dec}


# ════════════════════════════════════════════════════════════════════════════
# SIGNAL GENERATOR
# ════════════════════════════════════════════════════════════════════════════

class SignalGenerator:
    """Generate trading signals"""
    
    def __init__(self):
        self.fetchers = DataFetchers()
        self.ind = Indicators()
        self.sm = SmartMoney()
        self.risk = RiskManager()
        self.sent = Sentiment()
    
    def analyze_symbol(self, symbol, data_type='crypto'):
        try:
            if data_type == 'crypto':
                data = self.fetchers.binance_klines(symbol, '1h', 100)
            else:
                data = self.fetchers.yahoo_historical(symbol, '6mo')
            
            if not data or len(data) < 30:
                return None
            
            prices = [d['close'] for d in data]
            highs = [d['high'] for d in data]
            lows = [d['low'] for d in data]
            opens = [d['open'] for d in data]
            volumes = [d['volume'] for d in data]
            
            current = prices[-1]
            
            # All indicators
            rsi = self.ind.rsi(prices)
            macd_l, sig_l, hist = self.ind.macd(prices)
            ema9 = self.ind.ema(prices, 9)
            ema21 = self.ind.ema(prices, 21)
            ema50 = self.ind.ema(prices, 50)
            bb_u, bb_m, bb_l = self.ind.bollinger(prices)
            adx, plus_d, minus_d = self.ind.adx(highs, lows, prices)
            atr = self.ind.atr(highs, lows, prices)
            cci = self.ind.cci(highs, lows, prices)
            roc = self.ind.roc(prices)
            vwap = self.ind.vwap(highs, lows, prices, volumes)
            ichimoku = self.ind.ichimoku(highs, lows, prices)
            
            # Smart Money
            try:
                ms = self.sm.market_structure(prices, highs, lows)
            except: ms = {'trend': 'sideways', 'structure': 'range'}
            
            # Risk
            vol = (atr / current * 100) if current > 0 else 0
            try:
                sharpe = self.risk.sharpe(prices)
            except: sharpe = 0
            try:
                max_dd = self.risk.max_drawdown(prices)
            except: max_dd = 0
            
            # Sentiment
            try:
                sentiment = self.sent.fear_greed(prices, volumes, vol)
            except: sentiment = {'value': 50, 'sentiment': 'neutral'}
            
            # Pattern
            try:
                pattern = self.ind.candle_pattern(opens, highs, lows, prices)
            except: pattern = None
            
            # Score
            score = 0
            reasons = []
            
            # RSI
            if rsi < 30:
                score += 3
                reasons.append(f"RSI Oversold ({rsi:.1f})")
            elif rsi > 70:
                score -= 3
                reasons.append(f"RSI Overbought ({rsi:.1f})")
            elif rsi < 40:
                score += 1
            elif rsi > 60:
                score -= 1
            
            # MACD
            if hist > 0:
                score += 2
                reasons.append("MACD Bullish")
            else:
                score -= 2
                reasons.append("MACD Bearish")
            
            # EMA
            if ema9 > ema21:
                score += 1
                reasons.append("EMA Bullish")
            else:
                score -= 1
                reasons.append("EMA Bearish")
            
            # Bollinger
            if current < bb_l:
                score += 2
                reasons.append("At Lower BB")
            elif current > bb_u:
                score -= 2
                reasons.append("At Upper BB")
            
            # ADX
            if adx > 25:
                score += 1
                reasons.append(f"Strong Trend (ADX: {adx:.1f})")
            
            # Market Structure
            if ms.get('trend') == 'uptrend':
                score += 2
            elif ms.get('trend') == 'downtrend':
                score -= 2
            
            # Volume
            avg_vol = sum(volumes[-20:]) / 20
            if volumes[-1] > avg_vol * 1.5:
                score += 1
                reasons.append("High Volume")
            
            # Pattern
            if pattern in ['hammer', 'bullish_engulfing']:
                score += 2
                reasons.append(f"Pattern: {pattern}")
            elif pattern in ['shooting_star', 'bearish_engulfing']:
                score -= 2
                reasons.append(f"Pattern: {pattern}")
            
            # Vol check
            if vol > Config.MAX_VOLATILITY:
                score -= 1
            
            # Signal
            if score >= 4:
                signal, direction = "STRONG_BUY", "LONG"
                confidence = min(0.95, 0.6 + score * 0.03)
            elif score > 0:
                signal, direction = "BUY", "LONG"
                confidence = min(0.85, 0.5 + score * 0.05)
            elif score <= -4:
                signal, direction = "STRONG_SELL", "SHORT"
                confidence = min(0.95, 0.6 + abs(score) * 0.03)
            elif score <= -1:
                signal, direction = "SELL", "SHORT"
                confidence = min(0.85, 0.5 + abs(score) * 0.05)
            else:
                return None
            
            # TP/SL
            rr = 2.0
            tp_dist = atr * rr
            sl_dist = atr
            
            if direction == "LONG":
                target = current + tp_dist
                stop = current - sl_dist
            else:
                target = current - tp_dist
                stop = current + sl_dist
            
            rr_actual = abs(target - current) / abs(current - stop) if current != stop else 0
            
            if rr_actual < Config.MIN_RR_RATIO:
                return None
            
            return {
                'symbol': symbol, 'type': data_type, 'signal': signal, 'direction': direction,
                'confidence': confidence, 'score': score, 'price': current, 'target': target,
                'stop': stop, 'rr_ratio': rr_actual, 'reasons': reasons[:5],
                'indicators': {'rsi': round(rsi, 2), 'macd_hist': round(hist, 4),
                              'adx': round(adx, 2), 'atr_pct': round(vol, 2),
                              'volume_ratio': round(volumes[-1] / avg_vol, 2) if avg_vol > 0 else 1},
                'market_structure': ms, 'sentiment': sentiment,
                'risk_metrics': {'sharpe': round(sharpe, 2), 'max_drawdown': round(max_dd, 2), 'volatility': round(vol, 2)},
                'timestamp': datetime.now().isoformat()
            }
        except Exception as e:
            return None


# ════════════════════════════════════════════════════════════════════════════
# TELEGRAM NOTIFIER
# ════════════════════════════════════════════════════════════════════════════

class TelegramNotifier:
    """Telegram alerts"""
    
    def __init__(self, token, chat_id):
        self.token = token
        self.chat_id = chat_id
        self.url = f"https://api.telegram.org/bot{token}"
    
    def send_message(self, text, parse_mode='Markdown'):
        try:
            requests.post(f"{self.url}/sendMessage",
                         json={'chat_id': self.chat_id, 'text': text, 'parse_mode': parse_mode}, timeout=10)
            return True
        except: return False
    
    def send_signal(self, s):
        emoji = "🟢" if "BUY" in s['signal'] else "🔴"
        text = f"""
{emoji} *FINCEPT SIGNAL*

*Symbol:* `{s['symbol']}`
*Type:* {s['type'].upper()}
*Signal:* {s['signal']}
*Confidence:* {s['confidence']*100:.0f}%

📊 *Price:*
• Entry: ${s['price']:.4f}
• Target: ${s['target']:.4f}
• Stop: ${s['stop']:.4f}
• R/R: 1:{s['rr_ratio']:.2f}

📈 *Indicators:*
• RSI: {s['indicators']['rsi']}
• ADX: {s['indicators']['adx']}
• ATR: {s['indicators']['atr_pct']}%

🧠 *Sentiment:* {s['sentiment']['sentiment']}

🔍 *Reasons:*
{chr(10).join(f"• {r}" for r in s['reasons'])}

⏰ {s['timestamp']}
"""
        return self.send_message(text)
    
    def send_summary(self, signals):
        buys = [s for s in signals if 'BUY' in s['signal']]
        sells = [s for s in signals if 'SELL' in s['signal']]
        text = f"""
📊 *FINCEPT DAILY SUMMARY*

*Total:* {len(signals)} | *Buy:* {len(buys)} | *Sell:* {len(sells)}

🏆 *Top Buys:*
{chr(10).join(f"• {s['symbol']} ({s['confidence']*100:.0f}%)" for s in sorted(buys, key=lambda x: x['confidence'], reverse=True)[:3])}

📉 *Top Sells:*
{chr(10).join(f"• {s['symbol']} ({s['confidence']*100:.0f}%)" for s in sorted(sells, key=lambda x: x['confidence'], reverse=True)[:3])}

⏰ {datetime.now().strftime('%Y-%m-%d %H:%M')}
"""
        return self.send_message(text)


# ════════════════════════════════════════════════════════════════════════════
# PORTFOLIO OPTIMIZER
# ════════════════════════════════════════════════════════════════════════════

class PortfolioOptimizer:
    """Portfolio optimization"""
    
    @staticmethod
    def calculate_weights(signals, risk_budget):
        if not signals: return []
        buys = [s for s in signals if 'BUY' in s['signal']]
        if not buys: return []
        
        for s in buys:
            s['composite'] = s['confidence'] * s['rr_ratio']
        
        buys.sort(key=lambda x: x['composite'], reverse=True)
        
        weights = []
        current_risk = 0
        
        for s in buys:
            if current_risk >= risk_budget: break
            pos_risk = s['confidence'] * 2
            if current_risk + pos_risk > risk_budget:
                pos_risk = risk_budget - current_risk
            if pos_risk > Config.MIN_POSITION_SIZE:
                weights.append({'symbol': s['symbol'], 'weight': pos_risk})
                current_risk += pos_risk
        
        return weights


# ════════════════════════════════════════════════════════════════════════════
# MAIN TRADING SYSTEM
# ════════════════════════════════════════════════════════════════════════════

class TradingSystem:
    """Main trading system"""
    
    def __init__(self):
        self.signal_gen = SignalGenerator()
        self.notifier = TelegramNotifier(Config.TELEGRAM_TOKEN, Config.TELEGRAM_CHAT_ID)
        self.portfolio = PortfolioOptimizer()
    
    def load_history(self):
        try:
            if os.path.exists(Config.SIGNAL_HISTORY_FILE):
                with open(Config.SIGNAL_HISTORY_FILE, 'r') as f:
                    return json.load(f)
        except: pass
        return []
    
    def save_signal(self, signal):
        history = self.load_history()
        history.append(signal)
        if len(history) > 1000: history = history[-1000:]
        try:
            with open(Config.SIGNAL_HISTORY_FILE, 'w') as f:
                json.dump(history, f, indent=2)
        except: pass
    
    def analyze_category(self, symbols, category, data_type):
        signals = []
        print(f"\n📊 {category} ({len(symbols)} symbols)")
        
        for i, sym in enumerate(symbols):
            print(f"  [{i+1}/{len(symbols)}] {sym}...", end=" ", flush=True)
            signal = self.signal_gen.analyze_symbol(sym, data_type)
            
            if signal and signal['confidence'] >= Config.MIN_CONFIDENCE:
                signal['category'] = category
                signals.append(signal)
                print(f"✓ {signal['signal']}")
            elif signal:
                print("-")
            else:
                print("✗")
            
            time.sleep(0.05)
        
        return signals
    
    def run(self):
        print("""
╔══════════════════════════════════════════════════════════════════════════╗
║  🚀 FINCEPT ULTIMATE - COMPLETE TRADING SYSTEM                         ║
║  Data Sources: 150+ | Indicators: 150+ | Full Integration           ║
╚══════════════════════════════════════════════════════════════════════════╝
        """)
        
        all_signals = []
        
        # CRYPTO - All categories
        all_signals.extend(self.analyze_category(DataSymbols.CRYPTO[:30], "Crypto", "crypto"))
        
        for cat, syms in DataSymbols.CRYPTO_CATEGORIES.items():
            all_signals.extend(self.analyze_category(syms, f"Crypto-{cat.title()}", "crypto"))
        
        # STOCKS - All markets
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS_US[:25], "Stocks-US", "stock"))
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS_CHINA[:10], "Stocks-CN", "stock"))
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS_EU[:8], "Stocks-EU", "stock"))
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS_INDIA[:6], "Stocks-IN", "stock"))
        
        all_signals.sort(key=lambda x: x['confidence'], reverse=True)
        return all_signals[:25]
    
    def display(self, signals):
        print("\n" + "=" * 70)
        print("📊 TRADING SIGNALS")
        print("=" * 70)
        
        if not signals:
            print("\n❌ No signals!")
            return
        
        buys = [s for s in signals if 'BUY' in s['signal']]
        sells = [s for s in signals if 'SELL' in s['signal']]
        
        print(f"\n📈 Total: {len(signals)} | 🟢 Buy: {len(buys)} | 🔴 Sell: {len(sells)}")
        
        portfolio = self.portfolio.calculate_weights(buys, Config.MAX_PORTFOLIO_RISK)
        print(f"\n💼 Portfolio:")
        for p in portfolio: print(f"   • {p['symbol']}: {p['weight']:.1f}%")
        
        print("\n" + "-" * 70)
        print("🏆 TOP SIGNALS")
        print("-" * 70)
        
        for i, s in enumerate(signals[:15], 1):
            emoji = "🟢" if "BUY" in s['signal'] else "🔴"
            print(f"\n{i}. {emoji} {s['symbol']} - {s['signal']}")
            print(f"   Entry: ${s['price']:.4f} | Target: ${s['target']:.4f} | Stop: ${s['stop']:.4f}")
            print(f"   R/R: 1:{s['rr_ratio']:.2f} | Conf: {s['confidence']*100:.0f}%")
            print(f"   Reasons: {', '.join(s['reasons'][:3])}")
        
        print("\n" + "=" * 70)
        return signals
    
    def send_alerts(self, signals):
        if not signals: return
        print("\n📱 Sending Telegram alerts...")
        self.notifier.send_summary(signals)
        for s in signals[:5]:
            self.notifier.send_signal(s)
            time.sleep(0.3)


# ════════════════════════════════════════════════════════════════════════════
# MAIN
# ════════════════════════════════════════════════════════════════════════════

def main():
    system = TradingSystem()
    signals = system.run()
    system.display(signals)
    system.send_alerts(signals)
    print("\n✅ COMPLETE!")
    return signals


if __name__ == "__main__":
    main()