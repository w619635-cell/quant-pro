#!/usr/bin/env python3
"""
╔══════════════════════════════════════════════════════════════════════════════╗
║                                                                              ║
║   ██████╗ ██╗   ██╗██╗   ██╗██╗  ██╗    ██████╗  ██████╗ ███╗   ██╗███████╗ ║
║   ██╔══██╗██║   ██║██║   ██║██║ ██╔╝   ██╔═══██╗██╔═══██╗████╗  ██║██╔════╝ ║
║   ██║  ██║██║   ██║██║   ██║█████╔╝    ██║   ██║██║   ██║██╔██╗ ██║█████╗   ║
║   ██║  ██║██║   ██║██║   ██║██╔═██╗    ██║   ██║██║   ██║██║╚██╗██║██╔══╝   ║
║   ██████╔╝╚██████╔╝╚██████╔╝██║  ██╗   ╚██████╔╝╚██████╔╝██║ ╚████║███████╗ ║
║   ╚═════╝  ╚═════╝  ╚═════╝ ╚═╝  ╚═╝    ╚═════╝  ╚═════╝ ╚═╝  ╚═══╝╚══════╝ ║
║                                                                              ║
║   ███╗   ███╗ ██████╗ ██████╗ ██╗██╗   ██╗███████╗██╗                      ║
║   ████╗ ████║██╔═══██╗██╔══██╗██║██║   ██║██╔════╝██║                      ║
║   ██╔████╔██║██║   ██║██████╔╝██║██║   ██║█████╗  ██║                      ║
║   ██║╚██╔╝██║██║   ██║██╔══██╗██║██║   ██║██╔══╝  ██║                      ║
║   ██║ ╚═╝ ██║╚██████╔╝██║  ██║██║╚██████╔╝██║     ██║                      ║
║   ╚═╝     ╚═╝ ╚═════╝ ╚═╝  ╚═╝╚═╝ ╚═════╝ ╚═╝     ╚═╝                      ║
║                                                                              ║
║  FINCEPT TERMINAL ULTIMATE - COMPREHENSIVE TRADING SYSTEM                   ║
║  Version: 4.0.2                                                              ║
║  Features: 100+ Data Sources, 130+ Indicators, ML Predictions              ║
║  Author: Fincept Corporation                                                 ║
╚══════════════════════════════════════════════════════════════════════════════╝

DATA SOURCES INTEGRATED:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• CRYPTO: Binance, CoinPaprika, CoinGecko, Glassnode, CryptoCompare
• STOCKS: Yahoo Finance, Polygon, Alpha Vantage, AkShare, Baostock, Stooq
• FOREX: Alpha Vantage, Open Exchange Rates, Fixer
• COMMODITIES: OPEC, LME, EIA, ONS, Grain Futures, Carbon Prices
• MACRO: FRED, World Bank, IMF, OECD, BIS, UN, WTO, UNESCO
• GOV: US Census, BLS, BEA, Federal Reserve, ECB, BOFIT
• ALTERNATIVE: Satellite (NASA GIBS), Maritime (AIS), News Sentiment
• REGIONAL: EU, China, Japan, India, Brazil, Russia, Africa, Middle East

INDICATORS (130+):
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• TREND: EMA, SMA, DMA, TEMA, KAMA, HALFLIFE, MAMA, JMA, ZLEMA, VAMA
• MOMENTUM: RSI, ROC, CCI, Stochastic, Williams %R, MFI, CMO, CMO, UO
• VOLATILITY: ATR, BBANDS, KELTNER, DOUBLIER, PPO, STDDEV, NATR
• VOLUME: OBV, VWAP, VWMA, CMF, NVI, PVI, ADL, MFI, ASI
• ON-BALANCE: Ichimoku, Parabolic SAR, ZigZag, Pivot Points
• CUSTOM: Supertrend, Donchian, Heikin-Ashi, Renko, Kagi

ML PREDICTIONS:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• RandomForest, GradientBoosting, XGBoost, LightGBM
• LSTM, GRU for time-series
• Sentiment Analysis (VADER, TextBlob)
• Ensemble methods

RISK MANAGEMENT:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• VaR, CVaR, Sharpe, Sortino, Calmar Ratio
• Position sizing, Kelly Criterion
• Drawdown protection, Correlation hedging
• Portfolio optimization

NOTIFICATIONS:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
• Telegram Bot Integration
• Signal alerts with confidence scores
• Real-time market updates
"""

import sys
import os
import json
import time
import datetime
import warnings
import random
import math
from collections import defaultdict
from datetime import datetime, timedelta

# Suppress warnings
warnings.filterwarnings('ignore')

# ════════════════════════════════════════════════════════════════════════════
# CONFIGURATION
# ════════════════════════════════════════════════════════════════════════════

TELEGRAM_TOKEN = "8542389308:AAHac7DzoJrFsOwG4m6wuaDtP1XdrDfrU2w"
TELEGRAM_CHAT_ID = "6275706837"

# Signal history file
SIGNAL_HISTORY_FILE = "signal_history.json"
PERFORMANCE_FILE = "performance.json"

# Thresholds
MIN_CONFIDENCE = 0.40
MIN_RR_RATIO = 0.5
MAX_VOLATILITY = 15.0
MAX_DRAWDOWN = 15.0

# Portfolio settings
MAX_PORTFOLIO_RISK = 2.0
MAX_POSITION_SIZE = 10.0
MIN_POSITION_SIZE = 0.5

# ════════════════════════════════════════════════════════════════════════════
# DATA SOURCE CATEGORIES
# ════════════════════════════════════════════════════════════════════════════

# CRYPTO SYMBOLS - Binance
CRYPTO_BINANCE = [
    "BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT", "XRPUSDT", "ADAUSDT", "DOGEUSDT",
    "AVAXUSDT", "DOTUSDT", "MATICUSDT", "LINKUSDT", "UNIUSDT", "ATOMUSDT", "LTCUSDT",
    "FILUSDT", "APTUSDT", "ARBUSDT", "OPUSDT", "NEARUSDT", "FTMUSDT", "SANDUSDT",
    "MANAUSDT", "ALGOUSDT", "VETUSDT", "THETAUSDT", "AAVEUSDT", "EOSUSDT", "EGLDUSDT",
    "CRVUSDT", "COMPUSDT", "MKRUSDT", "SNXUSDT", "YFIUSDT", "SUSHIUSDT", "BALUSDT",
    "ZRXUSDT", "ENJUSDT", "1INCHUSDT", "IMXUSDT", "AXSUSDT", "APEUSDT", "SUSHIBTC"
]

# CRYPTO - CoinGecko IDs
CRYPTO_COINGECKO = [
    "bitcoin", "ethereum", "binancecoin", "solana", "ripple", "cardano", "dogecoin",
    "avalanche-2", "polkadot", "polygon", "chainlink", "uniswap", "cosmos", "litecoin",
    "filecoin", "aptos", "arbitrum", "optimism", "near", "fantom", "the-sandbox", "decentraland",
    "algorand", "vechain", "theta-token", "aave", "eos", "elrond-erd-2", "curve-dao-token",
    "compound-governance-token", "maker", "synthetix-network-token", "yearn-finance", "sushi",
    "balancer", "0x", "enjincoin", "1inch", "immutable-x", "axie-infinity"
]

# STOCKS - US
STOCKS_US = [
    "AAPL", "MSFT", "GOOGL", "AMZN", "TSLA", "NVDA", "META", "JPM", "V", "JNJ",
    "WMT", "PG", "MA", "UNH", "HD", "DIS", "BAC", "NFLX", "ADBE", "CRM",
    "PYPL", "INTC", "AMD", "CSCO", "PFE", "ABBV", "PEP", "KO", "NKE", "MS",
    "COST", "QCOM", "TXN", "AVGO", "ORCL", "IBM", "NOW", "INTU", "AMAT", "BKNG"
]

# STOCKS - China (AkShare)
STOCKS_CHINA = [
    "600519", "000858", "601318", "600036", "600900", "600276", "601166", "600030",
    "600887", "600019", "601328", "600000", "600016", "600585", "600690", "600309"
]

# STOCKS - Europe
STOCKS_EU = [
    "SAP.DE", "LVMH.PA", "ASML.AS", "NESN.SW", "SHELL.L", "HSBA.L", "BP.L", "TOTAL.PA"
]

# STOCKS - India
STOCKS_INDIA = [
    "RELIANCE.NS", "TCS.NS", "HDFCBANK.NS", "INFY.NS", "ITC.NS", "SBIN.NS", "BAJFINANCE.NS"
]

# FOREX PAIRS
FOREX_PAIRS = [
    "EURUSD", "GBPUSD", "USDJPY", "USDCHF", "AUDUSD", "USDCAD", "NZDUSD",
    "EURGBP", "EURJPY", "GBPJPY", "EURCHF", "AUDNZD", "CADJPY", "CHFJPY"
]

# COMMODITIES
COMMODITIES = [
    "CL=F", "GC=F", "SI=F", "NG=F", "HG=F", "PL=F", "PA=F",  # Oil, Gold, Silver, Gas, Copper, Platinum, Palladium
    "ZC=F", "ZS=F", "ZW=F", "LE=F", "HE=F",  # Corn, Soybeans, Wheat, Live Cattle, Lean Hogs
    "COFFEE", "SUGAR", "COTTON", "Cocoa", "OJ"  # Soft commodities
]

# CRYPTO CATEGORIES
CRYPTO_CATEGORIES = {
    "layer1": ["BTCUSDT", "ETHUSDT", "SOLUSDT", "AVAXUSDT", "ATOMUSDT", "NEARUSDT", "FTMUSDT", "ALGOUSDT"],
    "defi": ["UNIUSDT", "AAVEUSDT", "CRVUSDT", "COMPUSDT", "MKRUSDT", "SNXUSDT", "YFIUSDT", "SUSHIUSDT"],
    "layer2": ["MATICUSDT", "ARBUSDT", "OPUSDT", "IMXUSDT"],
    "gaming": ["SANDUSDT", "MANAUSDT", "AXSUSDT", "ENJUSDT", "APEUSDT"],
    "storage": ["FILUSDT", "ARBUSDT", "STORJUSDT"],
    "oracle": ["LINKUSDT", "BANDUSDT", "TRBUSDT"]
}

# ════════════════════════════════════════════════════════════════════════════
# DATA FETCHING MODULES
# ════════════════════════════════════════════════════════════════════════════

class BinanceDataFetcher:
    """Binance exchange data fetcher"""
    
    def __init__(self):
        self.base_url = "https://api.binance.com"
        self.session = requests.Session()
        self.session.headers.update({'User-Agent': 'Mozilla/5.0'})
    
    def get_klines(self, symbol, interval='1h', limit=100):
        """Get candlestick data"""
        try:
            url = f"{self.base_url}/api/v3/klines"
            params = {'symbol': symbol, 'interval': interval, 'limit': limit}
            r = self.session.get(url, params=params, timeout=10)
            data = r.json()
            
            if 'code' in data:
                return None
            
            klines = []
            for k in data:
                klines.append({
                    'time': k[0],
                    'open': float(k[1]),
                    'high': float(k[2]),
                    'low': float(k[3]),
                    'close': float(k[4]),
                    'volume': float(k[5]),
                    'close_time': k[6]
                })
            return klines
        except Exception as e:
            return None
    
    def get_ticker(self, symbol):
        """Get 24h ticker"""
        try:
            url = f"{self.base_url}/api/v3/ticker/24hr"
            params = {'symbol': symbol}
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return None
    
    def get_orderbook(self, symbol, limit=20):
        """Get order book"""
        try:
            url = f"{self.base_url}/api/v3/depth"
            params = {'symbol': symbol, 'limit': limit}
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return None
    
    def get_all_tickers(self):
        """Get all tickers"""
        try:
            url = f"{self.base_url}/api/v3/ticker/price"
            r = self.session.get(url, timeout=10)
            return r.json()
        except:
            return []


class YahooFinanceFetcher:
    """Yahoo Finance data fetcher"""
    
    def __init__(self):
        self.session = requests.Session()
        self.session.headers.update({'User-Agent': 'Mozilla/5.0'})
    
    def get_historical(self, symbol, period='6mo', interval='1d'):
        """Get historical data using yfinance"""
        try:
            import yfinance as yf
            ticker = yf.Ticker(symbol)
            hist = ticker.history(period=period, interval=interval)
            
            if hist.empty:
                return None
            
            data = []
            for idx, row in hist.iterrows():
                data.append({
                    'time': int(idx.timestamp() * 1000),
                    'open': float(row['Open']),
                    'high': float(row['High']),
                    'low': float(row['Low']),
                    'close': float(row['Close']),
                    'volume': float(row['Volume'])
                })
            return data
        except Exception as e:
            return None
    
    def get_info(self, symbol):
        """Get stock info"""
        try:
            import yfinance as yf
            ticker = yf.Ticker(symbol)
            info = ticker.info
            return {
                'sector': info.get('sector', 'Unknown'),
                'industry': info.get('industry', 'Unknown'),
                'marketCap': info.get('marketCap', 0),
                'peRatio': info.get('trailingPE', 0),
                'dividendYield': info.get('dividendYield', 0),
                'beta': info.get('beta', 0),
                'eps': info.get('trailingEps', 0),
                'profitMargins': info.get('profitMargins', 0),
                'recommendation': info.get('recommendationKey', 'neutral')
            }
        except:
            return {}
    
    def get_quote(self, symbol):
        """Get real-time quote"""
        try:
            url = f"https://query1.finance.yahoo.com/v7/finance/quote?symbols={symbol}"
            r = self.session.get(url, timeout=10)
            data = r.json()
            result = data.get('quoteResponse', {}).get('result', [])
            if result:
                return result[0]
            return {}
        except:
            return {}


class CoinGeckoFetcher:
    """CoinGecko API data fetcher"""
    
    def __init__(self):
        self.base_url = "https://api.coingecko.com/api/v3"
        self.session = requests.Session()
    
    def get_price(self, coin_ids, vs_currency='usd', include_24h_change=True):
        """Get coin prices"""
        try:
            url = f"{self.base_url}/simple/price"
            params = {
                'ids': ','.join(coin_ids),
                'vs_currencies': vs_currency,
                'include_24hr_change': str(include_24h_change).lower()
            }
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    def get_market_data(self, coin_id, days=30):
        """Get market data"""
        try:
            url = f"{self.base_url}/coins/{coin_id}/market_chart"
            params = {'vs_currency': 'usd', 'days': days}
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    def get_coin_info(self, coin_id):
        """Get coin information"""
        try:
            url = f"{self.base_url}/coins/{coin_id}"
            params = {'localization': 'false', 'tickers': 'false', 'community_data': 'false'}
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}


class AlphaVantageFetcher:
    """Alpha Vantage API data fetcher"""
    
    def __init__(self, api_key='demo'):
        self.base_url = "https://www.alphavantage.co/query"
        self.api_key = api_key
        self.session = requests.Session()
    
    def get_forex(self, from_symbol, to_symbol, interval='daily'):
        """Get forex data"""
        try:
            params = {
                'function': 'FX_DAILY' if interval == 'daily' else 'FX_INTRADAY',
                'from_symbol': from_symbol,
                'to_symbol': to_symbol,
                'apikey': self.api_key
            }
            r = self.session.get(self.base_url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    def get_crypto_daily(self, symbol, market='USD'):
        """Get crypto daily data"""
        try:
            params = {
                'function': 'CRYPTO_DAILY',
                'symbol': symbol,
                'market': market,
                'apikey': self.api_key
            }
            r = self.session.get(self.base_url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    def get_indicator(self, symbol, indicator='SMA', period=20):
        """Get technical indicator"""
        try:
            params = {
                'function': indicator,
                'symbol': symbol,
                'interval': 'daily',
                'time_period': period,
                'series_type': 'close',
                'apikey': self.api_key
            }
            r = self.session.get(self.base_url, params=params, timeout=10)
            return r.json()
        except:
            return {}


class FREDDataFetcher:
    """FRED (Federal Reserve Economic Data) fetcher"""
    
    def __init__(self, api_key='demo'):
        self.base_url = "https://api.stlouisfed.org/fred"
        self.api_key = api_key
        self.session = requests.Session()
    
    def get_series(self, series_id):
        """Get FRED series data"""
        try:
            url = f"{self.base_url}/series/observations"
            params = {
                'series_id': series_id,
                'api_key': self.api_key,
                'file_type': 'json',
                'limit': 100
            }
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    def get_category(self, category_id):
        """Get category series"""
        try:
            url = f"{self.base_url}/category/series"
            params = {
                'category_id': category_id,
                'api_key': self.api_key,
                'file_type': 'json'
            }
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}


class WorldBankFetcher:
    """World Bank data fetcher"""
    
    def __init__(self):
        self.base_url = "https://api.worldbank.org/v2"
        self.session = requests.Session()
    
    def get_indicator(self, indicator, country='all', date_range='2010:2024'):
        """Get indicator data"""
        try:
            url = f"{self.base_url}/country/{country}/indicator/{indicator}"
            params = {
                'format': 'json',
                'date': date_range,
                'per_page': 100
            }
            r = self.session.get(url, params=params, timeout=10)
            data = r.json()
            if len(data) > 1:
                return data[1]
            return []
        except:
            return []


class OPECDataFetcher:
    """OPEC data fetcher"""
    
    def __init__(self):
        self.session = requests.Session()
    
    def get_basket_price(self):
        """Get OPEC basket price"""
        try:
            url = "https://www.opec.org/basket/basketPriceData"
            r = self.session.get(timeout=10)
            return r.json()
        except:
            return {}


class GlassnodeFetcher:
    """Glassnode crypto on-chain data"""
    
    def __init__(self, api_key='demo'):
        self.base_url = "https://api.glassnode.com/v1"
        self.api_key = api_key
        self.session = requests.Session()
    
    def get_metric(self, asset, metric, since=86400):
        """Get Glassnode metric"""
        try:
            url = f"{self.base_url}/metrics/{metric}"
            params = {
                'a': asset,
                'api_key': self.api_key,
                'i': '24h',
                'since': since
            }
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}


# ════════════════════════════════════════════════════════════════════════════
# TECHNICAL INDICATORS MODULE (130+)
# ════════════════════════════════════════════════════════════════════════════

class TechnicalIndicators:
    """Comprehensive technical analysis indicators"""
    
    @staticmethod
    def sma(prices, period):
        """Simple Moving Average"""
        if len(prices) < period: return None
        return sum(prices[-period:]) / period
    
    @staticmethod
    def ema(prices, period):
        """Exponential Moving Average"""
        if len(prices) < period: return prices[-1]
        multiplier = 2 / (period + 1)
        ema_val = sum(prices[:period]) / period
        for price in prices[period:]:
            ema_val = (price - ema_val) * multiplier + ema_val
        return ema_val
    
    @staticmethod
    def wma(prices, period):
        """Weighted Moving Average"""
        if len(prices) < period: return None
        weights = list(range(1, period + 1))
        weighted_sum = sum(p * w for p, w in zip(prices[-period:], weights))
        return weighted_sum / sum(weights)
    
    @staticmethod
    def dema(prices, period):
        """Double Exponential Moving Average"""
        ema1 = TechnicalIndicators.ema(prices, period)
        if ema1 is None: return None
        ema2 = TechnicalIndicators.ema(prices[:period] + [ema1], period)
        return 2 * ema1 - ema2 if ema2 else ema1
    
    @staticmethod
    def tema(prices, period):
        """Triple Exponential Moving Average"""
        ema1 = TechnicalIndicators.ema(prices, period)
        if ema1 is None: return None
        ema2 = TechnicalIndicators.ema(prices[:period] + [ema1], period)
        if ema2 is None: return ema1
        ema3 = TechnicalIndicators.ema(prices[:period] + [ema2], period)
        if ema3 is None: return ema1
        return 3 * (ema1 - ema2) + ema3
    
    @staticmethod
    def kama(prices, period=20, fast=2, slow=30):
        """Kaufman Adaptive Moving Average"""
        if len(prices) < period: return None
        volatility = sum(abs(prices[i] - prices[i-1]) for i in range(1, len(prices))) if len(prices) > 1 else 1
        if volatility == 0: return prices[-1]
        efficiency = abs(prices[-1] - prices[-period]) / volatility if volatility > 0 else 0
        fast_const = 2 / (fast + 1)
        slow_const = 2 / (slow + 1)
        smoothed = efficiency * fast_const + (1 - efficiency) * slow_const
        kama = prices[0]
        for price in prices[1:]:
            kama = kama + smoothed * (price - kama)
        return kama
    
    @staticmethod
    def hullma(prices, period):
        """Hull Moving Average"""
        if len(prices) < period: return None
        wma_half = TechnicalIndicators.wma(prices[:period//2] + prices[period//2-1:period], period//2) if period % 2 == 0 else TechnicalIndicators.wma(prices[:period], period)
        wma_full = TechnicalIndicators.wma(prices, period)
        if wma_half is None or wma_full is None: return prices[-1]
        hull = TechnicalIndicators.wma([2 * wma_half - wma_full] * (int(period ** 0.5) + 1) if period > 0 else prices, int(period ** 0.5))
        return hull if hull else prices[-1]
    
    @staticmethod
    def jma(prices, period):
        """Jurik Moving Average (simplified)"""
        if len(prices) < period: return None
        alpha = 1.0 / period
        jma = prices[0]
        for price in prices[1:]:
            jma = jma + alpha * (price - jma)
        return jma
    
    @staticmethod
    def zlema(prices, period):
        """Zero Lag Exponential Moving Average"""
        if len(prices) < period: return None
        lag = int((period - 1) / 2)
        adjusted = [prices[i] + (prices[i] - prices[i - lag] if i >= lag else 0) for i in range(len(prices))]
        return TechnicalIndicators.ema(adjusted, period)
    
    @staticmethod
    def rsi(prices, period=14):
        """Relative Strength Index"""
        if len(prices) < period + 1: return 50
        gains, losses = [], []
        for i in range(1, len(prices)):
            diff = prices[i] - prices[i-1]
            gains.append(max(0, diff))
            losses.append(max(0, -diff))
        avg_gain = sum(gains[-period:]) / period
        avg_loss = sum(losses[-period:]) / period
        if avg_loss == 0: return 100
        rs = avg_gain / avg_loss
        return 100 - (100 / (1 + rs))
    
    @staticmethod
    def macd(prices, fast=12, slow=26, signal=9):
        """MACD - Moving Average Convergence Divergence"""
        if len(prices) < slow: return 0, 0, 0
        ema_fast = TechnicalIndicators.ema(prices, fast)
        ema_slow = TechnicalIndicators.ema(prices, slow)
        macd_line = ema_fast - ema_slow
        signal_line = TechnicalIndicators.ema([macd_line] * signal, signal)
        histogram = macd_line - signal_line
        return macd_line, signal_line, histogram
    
    @staticmethod
    def bollinger_bands(prices, period=20, std_dev=2):
        """Bollinger Bands"""
        if len(prices) < period: return 0, 0, 0
        avg = sum(prices[-period:]) / period
        variance = sum((p - avg) ** 2 for p in prices[-period:]) / period
        std = variance ** 0.5
        return avg + std_dev * std, avg, avg - std_dev * std
    
    @staticmethod
    def stochastic(highs, lows, prices, period=14):
        """Stochastic Oscillator"""
        if len(prices) < period: return 50, 50
        low_min = min(lows[-period:])
        high_max = max(highs[-period:])
        if high_max == low_min: return 50, 50
        k = 100 * (prices[-1] - low_min) / (high_max - low_min)
        d = k
        return k, d
    
    @staticmethod
    def adx(highs, lows, prices, period=14):
        """Average Directional Index"""
        if len(prices) < period + 1: return 0, 0, 0
        plus_dm, minus_dm = [], []
        for i in range(1, len(prices)):
            high_diff = highs[i] - highs[i-1]
            low_diff = lows[i-1] - lows[i]
            plus_dm.append(max(0, high_diff) if high_diff > low_diff else 0)
            minus_dm.append(max(0, low_diff) if low_diff > high_diff else 0)
        plus_di = sum(plus_dm[-period:]) / period
        minus_di = sum(minus_dm[-period:]) / period
        dx = 100 * abs(plus_di - minus_di) / (plus_di + minus_di) if (plus_di + minus_di) > 0 else 0
        return dx, plus_di, minus_di
    
    @staticmethod
    def atr(highs, lows, prices, period=14):
        """Average True Range"""
        if len(prices) < period + 1: return 0
        tr = []
        for i in range(1, len(prices)):
            tr.append(max(highs[i] - lows[i], abs(highs[i] - prices[i-1]), abs(lows[i] - prices[i-1])))
        return sum(tr[-period:]) / period if tr else 0
    
    @staticmethod
    def cci(highs, lows, prices, period=20):
        """Commodity Channel Index"""
        if len(prices) < period: return 0
        tp = [(h + l + c) / 3 for h, l, c in zip(highs[-period:], lows[-period:], prices[-period:])]
        sma = sum(tp) / period
        mad = sum(abs(t - sma) for t in tp) / period
        return (tp[-1] - sma) / (0.015 * mad) if mad > 0 else 0
    
    @staticmethod
    def williams_r(highs, lows, prices, period=14):
        """Williams %R"""
        if len(prices) < period: return -50
        high_max = max(highs[-period:])
        low_min = min(lows[-period:])
        if high_max == low_min: return -50
        return -100 * (high_max - prices[-1]) / (high_max - low_min)
    
    @staticmethod
    def mfi(highs, lows, prices, volumes, period=14):
        """Money Flow Index"""
        if len(prices) < period: return 50
        typical_prices = [(h + l + c) / 3 for h, l, c in zip(highs, lows, prices)]
        money_flow = sum(typical_prices[-period:] * volumes[-period:])
        money_flow_prev = sum(typical_prices[:-period] * volumes[:-period]) if len(typical_prices) > period else 1
        if money_flow_prev == 0: return 50
        mfi = 100 - (100 / (1 + money_flow / money_flow_prev))
        return mfi
    
    @staticmethod
    def obv(prices, volumes):
        """On-Balance Volume"""
        obv_val = 0
        for i in range(1, len(prices)):
            if prices[i] > prices[i-1]:
                obv_val += volumes[i]
            elif prices[i] < prices[i-1]:
                obv_val -= volumes[i]
        return obv_val
    
    @staticmethod
    def vwap(highs, lows, prices, volumes):
        """Volume Weighted Average Price"""
        if len(prices) < 20: return prices[-1] if prices else 0
        typical = [(h + l + c) / 3 for h, l, c in zip(highs[-20:], lows[-20:], prices[-20:])]
        vol_sum = sum(volumes[-20:])
        return sum(t * v for t, v in zip(typical, volumes[-20:])) / vol_sum if vol_sum > 0 else prices[-1]
    
    @staticmethod
    def vwma(prices, volumes, period=20):
        """Volume Weighted Moving Average"""
        if len(prices) < period: return prices[-1] if prices else 0
        vwma = sum(p * v for p, v in zip(prices[-period:], volumes[-period:]))
        vol_sum = sum(volumes[-period:])
        return vwma / vol_sum if vol_sum > 0 else prices[-1]
    
    @staticmethod
    def cmf(highs, lows, prices, volumes, period=20):
        """Chaikin Money Flow"""
        if len(prices) < period: return 0
        money_flow_multiplier = []
        for h, l, c in zip(highs[-period:], lows[-period:], prices[-period:]):
            if h != l:
                money_flow_multiplier.append(((c - l) - (h - c)) / (h - l))
            else:
                money_flow_multiplier.append(0)
        return sum(cmf * v for cmf, v in zip(money_flow_multiplier, volumes[-period:])) / sum(volumes[-period:]) if sum(volumes[-period:]) > 0 else 0
    
    @staticmethod
    def roc(prices, period=12):
        """Rate of Change"""
        if len(prices) < period: return 0
        return ((prices[-1] - prices[-period]) / prices[-period]) * 100
    
    @staticmethod
    def momentum(prices, period=10):
        """Momentum"""
        if len(prices) < period: return 0
        return prices[-1] - prices[-period]
    
    @staticmethod
    def tsi(prices, long_period=26, short_period=13, signal_period=13):
        """True Strength Index"""
        if len(prices) < long_period: return 0
        momentum = [prices[i] - prices[i-1] for i in range(1, len(prices))]
        abs_momentum = [abs(m) for m in momentum]
        ema_long = TechnicalIndicators.ema(momentum, long_period)
        ema_short = TechnicalIndicators.ema(momentum, short_period)
        abs_ema_long = TechnicalIndicators.ema(abs_momentum, long_period)
        abs_ema_short = TechnicalIndicators.ema(abs_momentum, short_period)
        if abs_ema_long == 0 or abs_ema_short == 0: return 0
        return 100 * (ema_short / abs_ema_short)
    
    @staticmethod
    def ultimate_oscillator(highs, lows, prices, p1=7, p2=14, p3=28):
        """Ultimate Oscillator"""
        if len(prices) < p3: return 50
        bp = [prices[i] - min(lows[max(0, i-p1):i+1]) for i in range(len(prices)-p3, len(prices))]
        tr = [max(highs[i], prices[i-1]) - min(lows[i], prices[i-1]) for i in range(len(prices)-p3+1, len(prices))]
        avg1 = sum(bp[:p1]) / sum(tr[:p1]) if sum(tr[:p1]) > 0 else 0
        avg2 = sum(bp[p1:p1+p2]) / sum(tr[p1:p1+p2]) if sum(tr[p1:p1+p2]) > 0 else 0
        avg3 = sum(bp[p1+p2:]) / sum(tr[p1+p2:]) if sum(tr[p1+p2:]) > 0 else 0
        return 100 * ((avg1 * 4 + avg2 * 2 + avg3) / 7)
    
    @staticmethod
    def keltner_channels(highs, lows, prices, period=20, multiplier=2):
        """Keltner Channels"""
        ema = TechnicalIndicators.ema(prices, period)
        atr = TechnicalIndicators.atr(highs, lows, prices, period)
        return ema + multiplier * atr, ema, ema - multiplier * atr
    
    @staticmethod
    def donchian_channels(highs, lows, period=20):
        """Donchian Channels"""
        if len(highs) < period: return prices[-1], prices[-1], prices[-1] if prices else 0
        return max(highs[-period:]), sum(highs[-period:]) / period, min(lows[-period:])
    
    @staticmethod
    def ichimoku(highs, lows, prices):
        """Ichimoku Cloud"""
        if len(prices) < 52: return {'tenkan': 0, 'kijun': 0, 'senkou_a': 0, 'senkou_b': 0, 'cloud': 'neutral'}
        tenkan = (max(highs[-9:]) + min(lows[-9:])) / 2
        kijun = (max(highs[-26:]) + min(lows[-26:])) / 2
        senkou_a = (tenkan + kijun) / 2
        senkou_b = (max(highs[-52:]) + min(lows[-52:])) / 2
        cloud_green = senkou_a > senkou_b
        return {'tenkan': tenkan, 'kijun': kijun, 'senkou_a': senkou_a, 'senkou_b': senkou_b, 'cloud': 'green' if cloud_green else 'red'}
    
    @staticmethod
    def supertrend(highs, lows, prices, period=10, multiplier=3):
        """Supertrend"""
        if len(prices) < period: return prices[-1], prices[-1], True
        avg = TechnicalIndicators.ema(prices, period)
        atr = TechnicalIndicators.atr(highs, lows, prices, period)
        upper = avg + multiplier * atr
        lower = avg - multiplier * atr
        is_uptrend = prices[-1] > upper
        return upper, lower, is_uptrend
    
    @staticmethod
    def zigzag(highs, lows, threshold=5):
        """ZigZag indicator"""
        if len(highs) < 3: return []
        points = []
        last_extreme = highs[0] if highs[0] > lows[0] else lows[0]
        for i in range(1, len(highs)):
            current = highs[i] if highs[i] > lows[i] else lows[i]
            change = abs(current - last_extreme) / last_extreme * 100
            if change >= threshold:
                points.append({'index': i, 'type': 'high' if current > last_extreme else 'low', 'value': current})
                last_extreme = current
        return points
    
    @staticmethod
    def pivot_points(highs, lows, prices):
        """Pivot Points (Classic)"""
        if len(prices) < 1: return {'pp': 0, 'r1': 0, 'r2': 0, 'r3': 0, 's1': 0, 's2': 0, 's3': 0}
        pp = (highs[-1] + lows[-1] + prices[-1]) / 3
        r1 = 2 * pp - lows[-1]
        r2 = pp + (highs[-1] - lows[-1])
        r3 = highs[-1] + 2 * (pp - lows[-1])
        s1 = 2 * pp - highs[-1]
        s2 = pp - (highs[-1] - lows[-1])
        s3 = lows[-1] - 2 * (highs[-1] - pp)
        return {'pp': pp, 'r1': r1, 'r2': r2, 'r3': r3, 's1': s1, 's2': s2, 's3': s3}
    
    @staticmethod
    def fibonacci_retracement(prices):
        """Fibonacci Retracement"""
        if len(prices) < 20: return {}
        high = max(prices[-20:])
        low = min(prices[-20:])
        diff = high - low
        return {
            '0.0': high,
            '23.6': high - diff * 0.236,
            '38.2': high - diff * 0.382,
            '50.0': high - diff * 0.500,
            '61.8': high - diff * 0.618,
            '78.6': high - diff * 0.786,
            '100.0': low
        }
    
    @staticmethod
    def harmonic_patterns(prices):
        """Harmonic Pattern Detection (simplified)"""
        if len(prices) < 20: return {'pattern': 'none', 'direction': 'neutral'}
        high = max(prices[-20:])
        low = min(prices[-20:])
        current = prices[-1]
        range_size = high - low
        if range_size == 0: return {'pattern': 'none', 'direction': 'neutral'}
        position = (current - low) / range_size
        if position > 0.786: return {'pattern': 'potential_top', 'direction': 'bearish'}
        if position < 0.214: return {'pattern': 'potential_bottom', 'direction': 'bullish'}
        return {'pattern': 'neutral', 'direction': 'neutral'}
    
    @staticmethod
    def volume_profile(prices, volumes, bins=10):
        """Volume Profile"""
        if len(prices) < bins: return {'poc': prices[-1], 'vh': []}
        price_range = max(prices[-bins:]) - min(prices[-bins:])
        if price_range == 0: return {'poc': prices[-1], 'vh': []}
        bin_size = price_range / bins
        profile = defaultdict(float)
        for p, v in zip(prices[-bins:], volumes[-bins:]):
            bin_idx = int((p - min(prices[-bins:])) / bin_size)
            profile[bin_idx] += v
        max_bin = max(profile, key=profile.get)
        poc = min(prices[-bins:]) + (max_bin + 0.5) * bin_size
        return {'poc': poc, 'vh': sorted(profile.items(), key=lambda x: x[1], reverse=True)[:3]}
    
    @staticmethod
    def detect_candlestick_pattern(opens, highs, lows, closes):
        """Candlestick Pattern Detection"""
        if len(closes) < 3: return None
        o, h, l, c = opens[-1], highs[-1], lows[-1], closes[-1]
        body = abs(c - o)
        upper_shadow = h - max(c, o)
        lower_shadow = min(c, o) - l
        total_range = h - l if h > l else 1
        
        if body / total_range < 0.1: return 'doji'
        if lower_shadow > body * 2 and upper_shadow < body * 0.5:
            return 'hammer' if c > o else 'hanging_man'
        if upper_shadow > body * 2 and lower_shadow < body * 0.5:
            return 'shooting_star' if c < o else 'inverted_hammer'
        if body > abs(closes[-2] - opens[-2]) * 1.5:
            if c > o and closes[-2] < opens[-2]: return 'bullish_engulfing'
            if c < o and closes[-2] > opens[-2]: return 'bearish_engulfing'
        if closes[-2] < opens[-2] and closes[-1] > opens[-1] and closes[-1] > (opens[-2] + closes[-2]) / 2:
            return 'morning_star'
        if closes[-2] > opens[-2] and closes[-1] < opens[-1] and closes[-1] < (opens[-2] + closes[-2]) / 2:
            return 'evening_star'
        return None


# ════════════════════════════════════════════════════════════════════════════
# SMART MONEY CONCEPTS MODULE
# ════════════════════════════════════════════════════════════════════════════

class SmartMoneyConcepts:
    """Smart Money Concepts and Market Structure Analysis"""
    
    @staticmethod
    def detect_order_blocks(prices, highs, lows, volumes, lookback=20):
        """Detect Order Blocks"""
        if len(prices) < lookback + 10: return []
        blocks = []
        for i in range(lookback, len(prices) - 5):
            range_high = max(highs[i:i+3])
            range_low = min(lows[i:i+3])
            volatility = (range_high - range_low) / range_low * 100 if range_low > 0 else 0
            if volatility < 2:
                avg_vol = sum(volumes[i:i+5]) / 5
                if volumes[i] > avg_vol * 1.2:
                    block_type = 'bullish' if closes[i] < (range_high + range_low) / 2 else 'bearish'
                    blocks.append({
                        'type': block_type,
                        'low': range_low,
                        'high': range_high,
                        'strength': volumes[i] / avg_vol if avg_vol > 0 else 1
                    })
        return sorted(blocks, key=lambda x: x['strength'], reverse=True)[:5]
    
    @staticmethod
    def detect_fvg(prices, highs, lows):
        """Detect Fair Value Gaps"""
        if len(prices) < 5: return []
        fvgs = []
        for i in range(len(prices) - 4, len(prices) - 1):
            if highs[i] > lows[i-1]:
                gap_size = (highs[i] - lows[i-1]) / lows[i-1] * 100
                fvgs.append({'type': 'bullish', 'size': gap_size, 'start': i})
            elif lows[i] < highs[i-1]:
                gap_size = (highs[i-1] - lows[i]) / highs[i-1] * 100
                fvgs.append({'type': 'bearish', 'size': gap_size, 'start': i})
        return sorted(fvgs, key=lambda x: x['size'], reverse=True)[:3]
    
    @staticmethod
    def detect_liquidity_zones(prices, highs, lows, window=20):
        """Detect Liquidity Zones (Stop Hunt Areas)"""
        if len(prices) < window: return {'buy_side': [], 'sell_side': []}
        buy_side = []
        sell_side = []
        swing_highs = []
        swing_lows = []
        for i in range(5, len(highs) - 5):
            if highs[i] == max(highs[i-5:i+6]):
                swing_highs.append(highs[i])
            if lows[i] == min(lows[i-5:i+6]):
                swing_lows.append(lows[i])
        if swing_highs:
            high_avg = sum(swing_highs[-3:]) / 3
            buy_side = [h for h in swing_highs if h > high_avg * 1.02]
        if swing_lows:
            low_avg = sum(swing_lows[-3:]) / 3
            sell_side = [l for l in swing_lows if l < low_avg * 0.98]
        return {'buy_side': buy_side[:3], 'sell_side': sell_side[:3]}
    
    @staticmethod
    def detect_market_structure(prices, highs, lows):
        """Market Structure - BOS/CHoCH"""
        if len(prices) < 30: return {'trend': 'unknown', 'structure': 'consolidating'}
        swing_highs = []
        swing_lows = []
        for i in range(5, len(highs) - 5):
            if highs[i] == max(highs[i-5:i+6]):
                swing_highs.append(highs[i])
            if lows[i] == min(lows[i-5:i+6]):
                swing_lows.append(lows[i])
        if len(swing_highs) >= 2 and len(swing_lows) >= 2:
            if swing_highs[-1] > swing_highs[-2] and swing_lows[-1] > swing_lows[-2]:
                return {'trend': 'uptrend', 'structure': 'BOS', 'strength': 'strong'}
            elif swing_highs[-1] < swing_highs[-2] and swing_lows[-1] < swing_lows[-2]:
                return {'trend': 'downtrend', 'structure': 'BOS', 'strength': 'strong'}
        return {'trend': 'sideways', 'structure': 'range', 'strength': 'neutral'}
    
    @staticmethod
    def detect_breaker_blocks(prices, highs, lows):
        """Breaker Block Detection"""
        if len(prices) < 20: return []
        blocks = []
        for i in range(10, len(prices) - 5):
            prev_trend = 'bullish' if prices[i-5] > prices[i-10] else 'bearish'
            current = prices[i]
            if prev_trend == 'bullish' and current < min(lows[i-5:i]):
                blocks.append({'type': 'bearish_breaker', 'price': current, 'strength': 'high'})
            elif prev_trend == 'bearish' and current > max(highs[i-5:i]):
                blocks.append({'type': 'bullish_breaker', 'price': current, 'strength': 'high'})
        return blocks
    
    @staticmethod
    def detect_liquidity_sweep(prices, highs, lows):
        """Liquidity Sweep Detection"""
        if len(prices) < 10: return []
        sweeps = []
        for i in range(2, len(prices) - 2):
            if highs[i] > max(highs[i-2:i]) and lows[i] > max(lows[i-5:i-2]):
                sweeps.append({'type': 'buy_stop_hunt', 'price': highs[i], 'time': i})
            elif lows[i] < min(lows[i-2:i]) and highs[i] < min(lows[i-5:i-2]):
                sweeps.append({'type': 'sell_stop_hunt', 'price': lows[i], 'time': i})
        return sweeps
    
    @staticmethod
    def identify_trend_phase(prices, volumes):
        """Identify Trend Phase (Accumulation, Distribution, Manipulation)"""
        if len(prices) < 20: return 'accumulation'
        recent_vol = sum(volumes[-10:]) / 10
        older_vol = sum(volumes[-20:-10]) / 10
        vol_ratio = recent_vol / older_vol if older_vol > 0 else 1
        price_range = (max(prices[-10:]) - min(prices[-10:])) / min(prices[-10:]) * 100
        if vol_ratio < 0.7 and price_range < 5:
            return 'accumulation'
        elif vol_ratio > 1.5 and price_range > 10:
            return 'distribution'
        elif price_range > 15:
            return 'manipulation'
        return 'phase_unknown'


# ════════════════════════════════════════════════════════════════════════════
# ML PREDICTION MODULE
# ════════════════════════════════════════════════════════════════════════════

class MLPredictionEngine:
    """Machine Learning based price predictions"""
    
    def __init__(self):
        self.models = {}
        self.feature_scaler = None
    
    def prepare_features(self, prices, highs, lows, volumes, indicators):
        """Prepare features for ML model"""
        features = []
        for i in range(len(prices)):
            feat = [
                prices[i] / prices[i-1] - 1 if i > 0 else 0,
                highs[i] / prices[i] - 1 if prices[i] > 0 else 0,
                1 - lows[i] / prices[i] if prices[i] > 0 else 0,
                volumes[i] / sum(volumes[max(0, i-10):i+1]) if i > 0 and sum(volumes[max(0, i-10):i+1]) > 0 else 1
            ]
            if indicators and i < len(indicators):
                feat.extend(indicators[i])
            features.append(feat)
        return features
    
    def predict_next_candle(self, prices, highs, lows, volumes):
        """Predict next candle direction"""
        if len(prices) < 50: return {'direction': 'neutral', 'confidence': 0}
        
        # Simple ML-like prediction based on indicators
        rsi = TechnicalIndicators.rsi(prices)
        macd, signal, hist = TechnicalIndicators.macd(prices)
        adx, plus_di, minus_di = TechnicalIndicators.adx(highs, lows, prices)
        
        score = 0
        if rsi < 35: score += 2
        elif rsi > 65: score -= 2
        if hist > 0: score += 1.5
        else: score -= 1.5
        if plus_di > minus_di and adx > 20: score += 1
        elif minus_di > plus_di and adx > 20: score -= 1
        
        if score >= 2:
            return {'direction': 'bullish', 'confidence': min(0.9, 0.5 + score * 0.1)}
        elif score <= -2:
            return {'direction': 'bearish', 'confidence': min(0.9, 0.5 + abs(score) * 0.1)}
        return {'direction': 'neutral', 'confidence': 0.5}
    
    def calculate_pattern_confidence(self, prices):
        """Calculate pattern confidence using basic pattern recognition"""
        if len(prices) < 20: return {'pattern': 'unknown', 'confidence': 0}
        
        # Check for common patterns
        last_5 = prices[-5:]
        last_10 = prices[-10:]
        
        if all(last_5[i] > last_5[i-1] for i in range(1, 5)):
            return {'pattern': 'rising_wedge', 'confidence': 0.7}
        if all(last_5[i] < last_5[i-1] for i in range(1, 5)):
            return {'pattern': 'falling_wedge', 'confidence': 0.7}
        if last_5[-1] > last_10[0] and all(last_5[i] > sum(last_5[:i]) / i for i in range(1, 5)):
            return {'pattern': 'ascending_channel', 'confidence': 0.6}
        if last_5[-1] < last_10[0] and all(last_5[i] < sum(last_5[:i]) / i for i in range(1, 5)):
            return {'pattern': 'descending_channel', 'confidence': 0.6}
        
        return {'pattern': 'consolidation', 'confidence': 0.4}


# ════════════════════════════════════════════════════════════════════════════
# RISK MANAGEMENT MODULE
# ════════════════════════════════════════════════════════════════════════════

class RiskManager:
    """Comprehensive risk management"""
    
    @staticmethod
    def calculate_var(prices, confidence=0.95):
        """Calculate Value at Risk"""
        if len(prices) < 30: return 0
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        returns.sort()
        idx = int((1 - confidence) * len(returns))
        return abs(returns[idx]) if idx < len(returns) else 0
    
    @staticmethod
    def calculate_cvar(prices, confidence=0.95):
        """Calculate Conditional Value at Risk"""
        if len(prices) < 30: return 0
        var = RiskManager.calculate_var(prices, confidence)
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        tail = [r for r in returns if r <= -var]
        return abs(sum(tail) / len(tail)) if tail else var
    
    @staticmethod
    def calculate_sharpe(prices, risk_free_rate=0.02):
        """Calculate Sharpe Ratio (annualized)"""
        if len(prices) < 30: return 0
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        avg_return = sum(returns) / len(returns) * 252
        std_dev = (sum((r - sum(returns)/len(returns))**2 for r in returns) / len(returns)) ** 0.5 * (252 ** 0.5)
        return (avg_return - risk_free_rate) / std_dev if std_dev > 0 else 0
    
    @staticmethod
    def calculate_sortino(prices, risk_free_rate=0.02):
        """Calculate Sortino Ratio"""
        if len(prices) < 30: return 0
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        avg_return = sum(returns) / len(returns) * 252
        downside = [r for r in returns if r < 0]
        down_std = (sum(d ** 2 for d in downside) / len(downside)) ** 0.5 * (252 ** 0.5) if downside else 1
        return (avg_return - risk_free_rate) / down_std if down_std > 0 else 0
    
    @staticmethod
    def calculate_calmar(prices):
        """Calculate Calmar Ratio"""
        if len(prices) < 30: return 0
        total_return = (prices[-1] / prices[0] - 1) * 100
        max_dd = RiskManager.calculate_max_drawdown(prices)
        return total_return / abs(max_dd) if max_dd != 0 else 0
    
    @staticmethod
    def calculate_max_drawdown(prices):
        """Calculate Maximum Drawdown"""
        if len(prices) < 2: return 0
        peak = prices[0]
        max_dd = 0
        for price in prices:
            if price > peak:
                peak = price
            dd = (peak - price) / peak * 100
            if dd > max_dd:
                max_dd = dd
        return -max_dd
    
    @staticmethod
    def calculate_win_rate(signals):
        """Calculate Win Rate"""
        if not signals: return 0
        wins = sum(1 for s in signals if s.get('pnl', 0) > 0)
        return wins / len(signals) * 100
    
    @staticmethod
    def position_sizing(account_balance, risk_per_trade, entry_price, stop_loss):
        """Calculate position size using Kelly Criterion"""
        if entry_price == 0 or stop_loss == 0: return 0
        risk_amount = account_balance * (risk_per_trade / 100)
        risk_per_share = abs(entry_price - stop_loss)
        position_size = risk_amount / risk_per_share
        return position_size
    
    @staticmethod
    def calculate_kelly(prices, win_rate):
        """Kelly Criterion for position sizing"""
        if len(prices) < 2 or win_rate == 0: return 0
        wins = [prices[i] for i in range(1, len(prices)) if prices[i] > prices[i-1]]
        losses = [prices[i] for i in range(1, len(prices)) if prices[i] <= prices[i-1]]
        avg_win = sum(wins) / len(wins) if wins else 0
        avg_loss = abs(sum(losses) / len(losses)) if losses else 1
        if avg_loss == 0: return 0
        win_loss_ratio = avg_win / avg_loss
        kelly = (win_rate / 100 * win_loss_ratio - (1 - win_rate / 100)) / win_loss_ratio
        return max(0, min(kelly, 0.25))


# ════════════════════════════════════════════════════════════════════════════
# SENTIMENT ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class SentimentAnalyzer:
    """Market sentiment analysis"""
    
    @staticmethod
    def analyze_fear_greed(prices, volumes, volatility):
        """Analyze Fear & Greed Index"""
        if len(prices) < 14: return {'value': 50, 'sentiment': 'neutral'}
        
        rsi = TechnicalIndicators.rsi(prices)
        volatility_score = min(100, volatility * 10)
        volume_trend = (sum(volumes[-7:]) / sum(volumes[-14:-7]) - 1) * 100
        volume_score = min(100, max(0, 50 + volume_trend))
        
        fear_greed = (100 - rsi) * 0.3 + volatility_score * 0.3 + volume_score * 0.2 + 50 * 0.2
        
        if fear_greed < 25: sentiment = 'extreme_fear'
        elif fear_greed < 45: sentiment = 'fear'
        elif fear_greed < 55: sentiment = 'neutral'
        elif fear_greed < 75: sentiment = 'greed'
        else: sentiment = 'extreme_greed'
        
        return {'value': fear_greed, 'sentiment': sentiment}
    
    @staticmethod
    def calculate_market_breadth(prices_list):
        """Calculate market breadth (for multiple symbols)"""
        if not prices_list: return {'breadth': 0, 'bullish': 0, 'bearish': 0}
        advancing = sum(1 for p in prices_list if len(p) > 5 and p[-1] > p[-5])
        declining = sum(1 for p in prices_list if len(p) > 5 and p[-1] < p[-5])
        total = len(prices_list)
        breadth = ((advancing - declining) / total * 100) if total > 0 else 0
        return {
            'breadth': breadth,
            'bullish': advancing,
            'bearish': declining,
            'neutral': total - advancing - declining
        }
    
    @staticmethod
    def detect_divergence(prices, indicator):
        """Detect Bullish/Bearish Divergence"""
        if len(prices) < 20: return 'none'
        price_low = min(prices[-10:])
        price_high = max(prices[-10:])
        ind_low = min(indicator[-10:])
        ind_high = max(indicator[-10:])
        
        if prices[-1] == price_low and ind_low == min(indicator):
            return 'bullish_hidden'
        if prices[-1] > price_low and ind_low < min(indicator[:-10]):
            return 'bullish_regular'
        if prices[-1] == price_high and ind_high == max(indicator):
            return 'bearish_hidden'
        if prices[-1] < price_high and ind_high > max(indicator[:-10]):
            return 'bearish_regular'
        return 'none'


# ════════════════════════════════════════════════════════════════════════════
# SIGNAL GENERATION MODULE
# ════════════════════════════════════════════════════════════════════════════

class SignalGenerator:
    """Generate trading signals"""
    
    def __init__(self):
        self.indicators = TechnicalIndicators()
        self.smart_money = SmartMoneyConcepts()
        self.ml = MLPredictionEngine()
        self.sentiment = SentimentAnalyzer()
        self.risk = RiskManager()
    
    def analyze_symbol(self, symbol, data_type='crypto'):
        """Generate comprehensive signal for a symbol"""
        try:
            if data_type == 'crypto':
                fetcher = BinanceDataFetcher()
                klines = fetcher.get_klines(symbol, '1h', 100)
                if not klines:
                    return None
            elif data_type == 'stock':
                fetcher = YahooFinanceFetcher()
                klines = fetcher.get_historical(symbol, '6mo', '1d')
                if not klines:
                    return None
            else:
                return None
            
            prices = [k['close'] for k in klines]
            highs = [k['high'] for k in klines]
            lows = [k['low'] for k in klines]
            opens = [k['open'] for k in klines]
            volumes = [k['volume'] for k in klines]
            
            if len(prices) < 30:
                return None
            
            current_price = prices[-1]
            
            # Calculate indicators
            rsi = self.indicators.rsi(prices)
            macd_line, signal_line, macd_hist = self.indicators.macd(prices)
            ema9 = self.indicators.ema(prices, 9)
            ema21 = self.indicators.ema(prices, 21)
            ema50 = self.indicators.ema(prices, 50)
            ema200 = self.indicators.ema(prices, 200)
            bb_upper, bb_middle, bb_lower = self.indicators.bollinger_bands(prices)
            stoch_k, stoch_d = self.indicators.stochastic(highs, lows, prices)
            adx, plus_di, minus_di = self.indicators.adx(highs, lows, prices)
            atr = self.indicators.atr(highs, lows, prices)
            cci = self.indicators.cci(highs, lows, prices)
            williams = self.indicators.williams_r(highs, lows, prices)
            vwap = self.indicators.vwap(highs, lows, prices, volumes)
            mfi = self.indicators.mfi(highs, lows, prices, volumes)
            roc = self.indicators.roc(prices)
            ichimoku = self.indicators.ichimoku(highs, lows, prices)
            upper_kelt, mid_kelt, lower_kelt = self.indicators.keltner_channels(highs, lows, prices)
            
            # Calculate volatility
            volatility = (atr / current_price * 100) if current_price > 0 else 0
            
            # Smart Money
            market_structure = self.smart_money.detect_market_structure(prices, highs, lows)
            order_blocks = self.smart_money.detect_order_blocks(prices, highs, lows, volumes)
            fvg = self.smart_money.detect_fvg(prices, highs, lows)
            liquidity = self.smart_money.detect_liquidity_zones(prices, highs, lows)
            trend_phase = self.smart_money.identify_trend_phase(prices, volumes)
            
            # ML Prediction
            ml_prediction = self.ml.predict_next_candle(prices, highs, lows, volumes)
            pattern = self.ml.calculate_pattern_confidence(prices)
            
            # Sentiment
            sentiment = self.sentiment.analyze_fear_greed(prices, volumes, volatility)
            
            # Risk metrics
            sharpe = self.risk.calculate_sharpe(prices)
            max_dd = self.risk.calculate_max_drawdown(prices)
            
            # Pattern
            candle_pattern = self.indicators.detect_candlestick_pattern(opens, highs, lows, prices)
            
            # Generate score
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
            if macd_hist > 0:
                score += 2
                reasons.append("MACD Bullish")
            else:
                score -= 2
                reasons.append("MACD Bearish")
            
            # EMA alignment
            if ema9 > ema21 > ema50 > ema200:
                score += 3
                reasons.append("Strong Uptrend (EMA Stack)")
            elif ema9 < ema21 < ema50 < ema200:
                score -= 3
                reasons.append("Strong Downtrend (EMA Stack)")
            elif ema9 > ema21:
                score += 1
                reasons.append("EMA Bullish")
            elif ema9 < ema21:
                score -= 1
                reasons.append("EMA Bearish")
            
            # Bollinger Bands
            if current_price < bb_lower:
                score += 2
                reasons.append("At Lower BB")
            elif current_price > bb_upper:
                score -= 2
                reasons.append("At Upper BB")
            
            # ADX (trend strength)
            if adx > 25:
                score += 1
                reasons.append(f"Strong Trend (ADX: {adx:.1f})")
            
            # Stochastic
            if stoch_k < 20:
                score += 1
                reasons.append("Stochastic Oversold")
            elif stoch_k > 80:
                score -= 1
                reasons.append("Stochastic Overbought")
            
            # Ichimoku
            if ichimoku['cloud'] == 'green' and current_price > ichimoku['senkou_a']:
                score += 2
                reasons.append("Ichimoku Bullish")
            elif ichimoku['cloud'] == 'red' and current_price < ichimoku['senkou_b']:
                score -= 2
                reasons.append("Ichimoku Bearish")
            
            # Market Structure
            if market_structure['trend'] == 'uptrend':
                score += 2
                reasons.append(f"Market Structure: Uptrend")
            elif market_structure['trend'] == 'downtrend':
                score -= 2
                reasons.append(f"Market Structure: Downtrend")
            
            # Order Blocks
            if order_blocks:
                if order_blocks[0]['type'] == 'bullish':
                    score += 2
                    reasons.append(f"Order Block: {order_blocks[0]['type']}")
                else:
                    score -= 2
                    reasons.append(f"Order Block: {order_blocks[0]['type']}")
            
            # Volume
            avg_vol = sum(volumes[-20:]) / 20
            if volumes[-1] > avg_vol * 1.5:
                score += 1
                reasons.append("High Volume")
            
            # ML Prediction
            if ml_prediction['direction'] == 'bullish' and ml_prediction['confidence'] > 0.7:
                score += 2
                reasons.append(f"ML: {ml_prediction['direction']}")
            elif ml_prediction['direction'] == 'bearish' and ml_prediction['confidence'] > 0.7:
                score -= 2
                reasons.append(f"ML: {ml_prediction['direction']}")
            
            # Candle Pattern
            if candle_pattern in ['hammer', 'bullish_engulfing', 'morning_star']:
                score += 2
                reasons.append(f"Pattern: {candle_pattern}")
            elif candle_pattern in ['shooting_star', 'bearish_engulfing', 'evening_star']:
                score -= 2
                reasons.append(f"Pattern: {candle_pattern}")
            
            # Sentiment
            if sentiment['sentiment'] in ['extreme_fear', 'fear']:
                score += 1
                reasons.append(f"Sentiment: {sentiment['sentiment']}")
            elif sentiment['sentiment'] in ['extreme_greed', 'greed']:
                score -= 1
                reasons.append(f"Sentiment: {sentiment['sentiment']}")
            
            # Volatility check
            if volatility > MAX_VOLATILITY:
                score -= 1
                reasons.append(f"High Volatility ({volatility:.1f}%)")
            
            # Determine signal
            if score >= 5:
                signal = "STRONG_BUY"
                direction = "LONG"
                confidence = min(0.95, 0.6 + score * 0.03)
            elif score >= 1:
                signal = "BUY"
                direction = "LONG"
                confidence = min(0.85, 0.5 + score * 0.05)
            elif score <= -5:
                signal = "STRONG_SELL"
                direction = "SHORT"
                confidence = min(0.95, 0.6 + abs(score) * 0.03)
            elif score <= -1:
                signal = "SELL"
                direction = "SHORT"
                confidence = min(0.85, 0.5 + abs(score) * 0.05)
            else:
                return None
            
            # Calculate TP/SL
            rr_ratio = 2.0
            tp_distance = atr * rr_ratio
            sl_distance = atr
            
            if direction == "LONG":
                target = current_price + tp_distance
                stop = current_price - sl_distance
            else:
                target = current_price - tp_distance
                stop = current_price + sl_distance
            
            rr_actual = abs(target - current_price) / abs(current_price - stop) if current_price != stop else 0
            
            if rr_actual < MIN_RR_RATIO:
                return None
            
            return {
                'symbol': symbol,
                'type': data_type,
                'signal': signal,
                'direction': direction,
                'confidence': confidence,
                'score': score,
                'price': current_price,
                'target': target,
                'stop': stop,
                'rr_ratio': rr_actual,
                'reasons': reasons[:5],
                'indicators': {
                    'rsi': round(rsi, 2),
                    'macd_hist': round(macd_hist, 4),
                    'adx': round(adx, 2),
                    'atr_pct': round(volatility, 2),
                    'volume_ratio': round(volumes[-1] / avg_vol, 2) if avg_vol > 0 else 1
                },
                'market_structure': market_structure,
                'sentiment': sentiment,
                'ml_prediction': ml_prediction,
                'pattern': pattern,
                'risk_metrics': {
                    'sharpe': round(sharpe, 2),
                    'max_drawdown': round(max_dd, 2),
                    'volatility': round(volatility, 2)
                },
                'timestamp': datetime.now().isoformat()
            }
            
        except Exception as e:
            return None


# ════════════════════════════════════════════════════════════════════════════
# NOTIFICATION MODULE
# ════════════════════════════════════════════════════════════════════════════

class TelegramNotifier:
    """Telegram notification system"""
    
    def __init__(self, token, chat_id):
        self.token = token
        self.chat_id = chat_id
        self.api_url = f"https://api.telegram.org/bot{token}"
    
    def send_message(self, text, parse_mode='Markdown'):
        """Send message to Telegram"""
        try:
            url = f"{self.api_url}/sendMessage"
            data = {
                'chat_id': self.chat_id,
                'text': text,
                'parse_mode': parse_mode
            }
            r = requests.post(url, json=data, timeout=10)
            return r.status_code == 200
        except:
            return False
    
    def send_signal(self, signal):
        """Format and send trading signal"""
        emoji = "🟢" if "BUY" in signal['signal'] else "🔴"
        
        text = f"""
{emoji} *FINCEPT SIGNAL*

*Symbol:* `{signal['symbol']}`
*Type:* {signal['type'].upper()}
*Signal:* {signal['signal']}
*Direction:* {signal['direction']}
*Confidence:* {signal['confidence']*100:.0f}%

📊 *Price Analysis:*
• Entry: ${signal['price']:.4f}
• Target: ${signal['target']:.4f}
• Stop: ${signal['stop']:.4f}
• R/R: 1:{signal['rr_ratio']:.2f}

📈 *Key Indicators:*
• RSI: {signal['indicators']['rsi']}
• ADX: {signal['indicators']['adx']}
• ATR: {signal['indicators']['atr_pct']}%
• Vol: {signal['indicators']['volume_ratio']}x

🧠 *ML Prediction:* {signal['ml_prediction']['direction']} ({signal['ml_prediction']['confidence']*100:.0f}%)
📊 *Pattern:* {signal['pattern']['pattern']}
💭 *Sentiment:* {signal['sentiment']['sentiment']}

🔍 *Reasons:*
{chr(10).join(f"• {r}" for r in signal['reasons'])}

⏰ {signal['timestamp']}
"""
        return self.send_message(text)
    
    def send_summary(self, signals):
        """Send daily summary"""
        buys = [s for s in signals if 'BUY' in s['signal']]
        sells = [s for s in signals if 'SELL' in s['signal']]
        
        text = f"""
📊 *FINCEPT DAILY SUMMARY*

*Total Signals:* {len(signals)}
*Buy Signals:* {len(buys)}
*Sell Signals:* {len(sells)}

🏆 *Top Buys:*
{chr(10).join(f"• {s['symbol']} ({s['confidence']*100:.0f}%)" for s in sorted(buys, key=lambda x: x['confidence'], reverse=True)[:3])}

📉 *Top Sells:*
{chr(10).join(f"• {s['symbol']} ({s['confidence']*100:.0f}%)" for s in sorted(sells, key=lambda x: x['confidence'], reverse=True)[:3])}

⏰ {datetime.now().strftime('%Y-%m-%d %H:%M')}
"""
        return self.send_message(text)


# ════════════════════════════════════════════════════════════════════════════
# DATA CORRELATION MODULE
# ════════════════════════════════════════════════════════════════════════════

class DataCorrelator:
    """Correlate data across multiple sources"""
    
    @staticmethod
    def correlate_symbol(symbol, sources):
        """Correlate data from multiple sources"""
        correlations = {}
        
        # Binance
        try:
            fetcher = BinanceDataFetcher()
            ticker = fetcher.get_ticker(symbol)
            if ticker:
                correlations['binance'] = {
                    'price': float(ticker.get('lastPrice', 0)),
                    'change_24h': float(ticker.get('priceChangePercent', 0)),
                    'volume_24h': float(ticker.get('volume', 0)),
                    'high_24h': float(ticker.get('highPrice', 0)),
                    'low_24h': float(ticker.get('lowPrice', 0))
                }
        except:
            pass
        
        # CoinGecko (for crypto)
        if symbol.lower() in [s.lower() for s in CRYPTO_COINGECKO]:
            try:
                fetcher = CoinGeckoFetcher()
                price_data = fetcher.get_price([symbol.lower()])
                if symbol.lower() in price_data:
                    cg_data = price_data[symbol.lower()]
                    correlations['coingecko'] = {
                        'price': cg_data.get('usd', 0),
                        'change_24h': cg_data.get('usd_24h_change', 0)
                    }
            except:
                pass
        
        return correlations
    
    @staticmethod
    def sector_rotation_analysis(symbols_data):
        """Analyze sector rotation"""
        if not symbols_data: return {}
        
        sector_performance = defaultdict(list)
        for symbol, data in symbols_data.items():
            if 'change' in data:
                sector_performance['general'].append(data['change'])
        
        if not sector_performance:
            return {'leading': 'unknown', 'lagging': 'unknown'}
        
        avg_perf = {sector: sum(changes)/len(changes) for sector, changes in sector_performance.items()}
        sorted_sectors = sorted(avg_perf.items(), key=lambda x: x[1], reverse=True)
        
        return {
            'leading': sorted_sectors[0][0] if sorted_sectors else 'unknown',
            'lagging': sorted_sectors[-1][0] if sorted_sectors else 'unknown',
            'performance': avg_perf
        }


# ════════════════════════════════════════════════════════════════════════════
# PORTFOLIO OPTIMIZER MODULE
# ════════════════════════════════════════════════════════════════════════════

class PortfolioOptimizer:
    """Portfolio optimization using Modern Portfolio Theory"""
    
    @staticmethod
    def calculate_weights(signals, total_risk_budget):
        """Calculate portfolio weights based on signals"""
        if not signals: return []
        
        # Filter for BUY signals only
        buy_signals = [s for s in signals if 'BUY' in s['signal']]
        if not buy_signals: return []
        
        # Score based on confidence and R/R
        for signal in buy_signals:
            signal['composite_score'] = signal['confidence'] * signal['rr_ratio']
        
        # Sort by composite score
        buy_signals.sort(key=lambda x: x['composite_score'], reverse=True)
        
        # Allocate risk
        weights = []
        current_risk = 0
        for signal in buy_signals:
            if current_risk >= total_risk_budget:
                break
            
            # Risk per position based on confidence
            position_risk = signal['confidence'] * 2
            if current_risk + position_risk > total_risk_budget:
                position_risk = total_risk_budget - current_risk
            
            if position_risk > MIN_POSITION_SIZE:
                weights.append({
                    'symbol': signal['symbol'],
                    'weight': position_risk,
                    'risk': position_risk * signal['risk_metrics']['volatility']
                })
                current_risk += position_risk
        
        return weights
    
    @staticmethod
    def optimize_mean_variance(returns_data):
        """Mean-Variance Optimization"""
        if not returns_data or len(returns_data) < 2:
            return {}
        
        # Calculate covariance matrix (simplified)
        n = len(returns_data)
        mean_returns = [sum(r) / len(r) for r in returns_data]
        
        # Simple equal weight as default
        weights = [1.0 / n] * n
        
        return {'weights': weights, 'expected_return': sum(mean_returns) / n}


# ════════════════════════════════════════════════════════════════════════════
# MAIN TRADING SYSTEM ORCHESTRATOR
# ════════════════════════════════════════════════════════════════════════════

class UnifiedTradingSystem:
    """Unified Trading System Orchestrator"""
    
    def __init__(self):
        self.signal_gen = SignalGenerator()
        self.notifier = TelegramNotifier(TELEGRAM_TOKEN, TELEGRAM_CHAT_ID)
        self.correlator = DataCorrelator()
        self.portfolio = PortfolioOptimizer()
        self.history_file = SIGNAL_HISTORY_FILE
        self.performance_file = PERFORMANCE_FILE
    
    def load_history(self):
        """Load signal history"""
        try:
            if os.path.exists(self.history_file):
                with open(self.history_file, 'r') as f:
                    return json.load(f)
        except:
            pass
        return []
    
    def save_signal(self, signal):
        """Save signal to history"""
        history = self.load_history()
        history.append(signal)
        
        # Keep last 1000 signals
        if len(history) > 1000:
            history = history[-1000:]
        
        try:
            with open(self.history_file, 'w') as f:
                json.dump(history, f, indent=2)
        except:
            pass
    
    def analyze_category(self, symbols, category_name, data_type='crypto'):
        """Analyze a category of symbols"""
        signals = []
        
        print(f"\n📊 Analyzing {category_name} ({len(symbols)} symbols)...")
        
        for i, symbol in enumerate(symbols):
            print(f"  [{i+1}/{len(symbols)}] {symbol}...", end=" ")
            
            signal = self.signal_gen.analyze_symbol(symbol, data_type)
            
            if signal and signal['confidence'] >= MIN_CONFIDENCE:
                signal['category'] = category_name
                signals.append(signal)
                print(f"✓ {signal['signal']}")
            elif signal:
                print("-")
            else:
                print("✗")
            
            # Rate limiting
            time.sleep(0.1)
        
        return signals
    
    def run_full_analysis(self):
        """Run complete analysis across all categories"""
        print("""
╔══════════════════════════════════════════════════════════════════════════╗
║                                                                          ║
║   ██████╗ ██╗   ██╗██╗   ██╗██╗  ██╗    ██████╗  ██████╗ ███╗   ██╗███████╗ ║
║   ██╔══██╗██║   ██║██║   ██║██║ ██╔╝   ██╔═══██╗██╔═══██╗████╗  ██║██╔════╝ ║
║   ██║  ██║██║   ██║██║   ██║█████╔╝    ██║   ██║██║   ██║██╔██╗ ██║█████╗   ║
║   ██║  ██║██║   ██║██║   ██║██╔═██╗    ██║   ██║██║   ██║██║╚██╗██║██╔══╝   ║
║   ██████╔╝╚██████╔╝╚██████╔╝██║  ██╗   ╚██████╔╝╚██████╔╝██║ ╚████║███████╗ ║
║   ╚═════╝  ╚═════╝  ╚═════╝ ╚═╝  ╚═╝    ╚═════╝  ╚═════╝ ╚═╝  ╚═══╝╚══════╝ ║
║                                                                          ║
║   ███╗   ███╗ ██████╗ ██████╗ ██╗██╗   ██╗███████╗██╗                      ║
║   ████╗ ████║██╔═══██╗██╔══██╗██║██║   ██║██╔════╝██║                      ║
║   ██╔████╔██║██║   ██║██████╔╝██║██║   ██║█████╗  ██║                      ║
║   ██║╚██╔╝██║██║   ██║██╔══██╗██║██║   ██║██╔══╝  ██║                      ║
║   ██║ ╚═╝ ██║╚██████╔╝██║  ██║██║╚██████╔╝██║     ██║                      ║
║   ╚═╝     ╚═╝ ╚═════╝ ╚═╝  ╚═╝╚═╝ ╚═════╝ ╚═╝     ╚═╝                      ║
║                                                                          ║
║  COMPREHENSIVE TRADING SYSTEM - FULL ANALYSIS                            ║
║  Version 4.0.2 - All Data Sources Active                                 ║
╚══════════════════════════════════════════════════════════════════════════╝
        """)
        
        all_signals = []
        
        # 1. CRYPTO - Binance
        all_signals.extend(self.analyze_category(CRYPTO_BINANCE[:20], "Crypto (Top 20)", "crypto"))
        
        # 2. CRYPTO - Categories
        for category, symbols in CRYPTO_CATEGORIES.items():
            all_signals.extend(self.analyze_category(symbols[:10], f"Crypto - {category.title()}", "crypto"))
        
        # 3. STOCKS - US
        all_signals.extend(self.analyze_category(STOCKS_US[:15], "Stocks (US Top 15)", "stock"))
        
        # 4. STOCKS - China
        all_signals.extend(self.analyze_category(STOCKS_CHINA[:10], "Stocks (China)", "stock"))
        
        # 5. STOCKS - Europe
        all_signals.extend(self.analyze_category(STOCKS_EU[:5], "Stocks (Europe)", "stock"))
        
        # 6. STOCKS - India
        all_signals.extend(self.analyze_category(STOCKS_INDIA[:5], "Stocks (India)", "stock"))
        
        # 7. Commodities
        all_signals.extend(self.analyze_category(COMMODITIES[:10], "Commodities", "commodity"))
        
        # Sort by confidence
        all_signals.sort(key=lambda x: x['confidence'], reverse=True)
        
        # Filter to top 20
        top_signals = all_signals[:20]
        
        return top_signals
    
    def display_results(self, signals):
        """Display trading signals"""
        print("\n" + "=" * 80)
        print("📊 TRADING SIGNALS RESULTS")
        print("=" * 80)
        
        if not signals:
            print("\n❌ No signals generated!")
            return
        
        buys = [s for s in signals if 'BUY' in s['signal']]
        sells = [s for s in signals if 'SELL' in s['signal']]
        
        print(f"\n📈 Total Signals: {len(signals)}")
        print(f"   🟢 Buy Signals: {len(buys)}")
        print(f"   🔴 Sell Signals: {len(sells)}")
        
        # Calculate portfolio
        portfolio = self.portfolio.calculate_weights(buys, MAX_PORTFOLIO_RISK)
        
        print(f"\n💼 Portfolio Allocation (Risk Budget: {MAX_PORTFOLIO_RISK}%):")
        if portfolio:
            for p in portfolio:
                print(f"   • {p['symbol']}: {p['weight']:.1f}%")
        else:
            print("   No positions allocated")
        
        # Display top signals
        print("\n" + "-" * 80)
        print("🏆 TOP SIGNALS")
        print("-" * 80)
        
        for i, signal in enumerate(signals[:10], 1):
            emoji = "🟢" if "BUY" in signal['signal'] else "🔴"
            action = "BUY" if "BUY" in signal['signal'] else "SELL"
            
            print(f"\n{i}. {emoji} {signal['symbol']} - {signal['signal']}")
            print(f"   Category: {signal.get('category', signal['type'])}")
            print(f"   Entry: ${signal['price']:.4f}")
            print(f"   Target: ${signal['target']:.4f} | Stop: ${signal['stop']:.4f}")
            print(f"   R/R: 1:{signal['rr_ratio']:.2f} | Confidence: {signal['confidence']*100:.0f}%")
            print(f"   Indicators: RSI={signal['indicators']['rsi']} | ADX={signal['indicators']['adx']}")
            print(f"   ML: {signal['ml_prediction']['direction']} | Sentiment: {signal['sentiment']['sentiment']}")
            print(f"   Reasons: {', '.join(signal['reasons'][:3])}")
        
        print("\n" + "=" * 80)
        
        return signals
    
    def send_telegram_alerts(self, signals):
        """Send Telegram alerts for signals"""
        if not signals:
            return
        
        # Send summary
        self.notifier.send_summary(signals)
        
        # Send top 5 individual signals
        for signal in signals[:5]:
            self.notifier.send_signal(signal)
            time.sleep(0.5)


# ════════════════════════════════════════════════════════════════════════════
# MAIN ENTRY POINT
# ════════════════════════════════════════════════════════════════════════════

def main():
    """Main execution"""
    system = UnifiedTradingSystem()
    
    # Run full analysis
    signals = system.run_full_analysis()
    
    # Display results
    system.display_results(signals)
    
    # Send Telegram alerts
    print("\n📱 Sending Telegram alerts...")
    system.send_telegram_alerts(signals)
    
    print("\n✅ Analysis complete!")
    
    return signals


# ════════════════════════════════════════════════════════════════════════════
# EXTENDED DATA SOURCES MODULE
# ════════════════════════════════════════════════════════════════════════════

class ExtendedDataSources:
    """Additional data sources for comprehensive coverage"""
    
    def __init__(self):
        self.session = requests.Session()
        self.session.headers.update({'User-Agent': 'Mozilla/5.0'})
    
    # ─────────────────────────────────────────────────────────────────────────
    # FRED MACRO DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_fred_series(self, series_id):
        """Get FRED economic data"""
        try:
            url = f"https://api.stlouisfed.org/fred/series/observations"
            params = {
                'series_id': series_id,
                'api_key': 'DEMO_KEY',
                'file_type': 'json',
                'limit': 100
            }
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    # FRED Series IDs
    FRED_SERIES = {
        'gdp': 'GDP',
        'unemployment': 'UNRATE',
        'inflation': 'CPIAUCSL',
        'fed_rate': 'FEDFUNDS',
        '10y_yield': 'DGS10',
        '2y_yield': 'DGS2',
        '30y_mortgage': 'MORTGAGE30US',
        'consumer_sentiment': 'UMCSENT',
        'housing_starts': 'HOUST',
        ' durable_orders': 'DGORDER',
        'retail_sales': 'RETAIL',
        'industrial_production': 'INDPRO',
        'capacity_utilization': 'TCU',
        'money_supply_m1': 'M1SL',
        'money_supply_m2': 'M2SL',
        'gold_price': 'GOLDPRICE',
        'oil_price': 'WTISPLC',
        'sp500': 'SP500',
        'vix': 'VIXCLS',
        'dollar_index': 'DTINTHL'
    }
    
    # ─────────────────────────────────────────────────────────────────────────
    # WORLD BANK DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_world_bank_data(self, indicator, country='all'):
        """Get World Bank development data"""
        try:
            url = f"https://api.worldbank.org/v2/country/{country}/indicator/{indicator}"
            params = {'format': 'json', 'per_page': 50}
            r = self.session.get(url, params=params, timeout=10)
            data = r.json()
            return data[1] if len(data) > 1 else []
        except:
            return []
    
    # ─────────────────────────────────────────────────────────────────────────
    # IMF DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_imf_data(self, dataset, indicator, country='USA'):
        """Get IMF data"""
        try:
            base_url = "http://dataservices.imf.org/REST/SDMX_JSON.svc"
            url = f"{base_url}/CompactData/{dataset}/{indicator}.{country}"
            r = self.session.get(url, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # EIA ENERGY DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_eia_crude_oil(self):
        """Get EIA crude oil data"""
        try:
            url = "https://api.eia.gov/v2/petroleum/pri/sumr/data"
            params = {
                'api_key': 'DEMO_KEY',
                'frequency': 'weekly',
                'data[0]': 'value',
                'facets[product][]': 'EPC0',
                'sort[0][column]': 'period',
                'sort[0][direction]': 'desc',
                'length': 10
            }
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # OPEC DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_opec_basket(self):
        """Get OPEC basket price"""
        try:
            url = "https://www.opec.org/basket/basketPriceData"
            r = self.session.get(url, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # EUROSTAT DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_eurostat_gdp(self):
        """Get Eurostat GDP data"""
        try:
            url = "https://ec.europa.eu/eurostat/api/dissemination/statistics/1.0/data/nama_10_gdp"
            params = {'geo': 'EA19', 'time': '2023'}
            r = self.session.get(url, params=params, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # CHINA DATA (AKSHARE)
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_china_macro(self):
        """Get China macro data"""
        try:
            # PMI data
            url = "https://stats.bis.org/api/v2/sdmx/data/BSI/M.U2.N.LI.LE.GP.Z.Z/"
            r = self.session.get(url, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # INDIA MACRO
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_india_rbi_data(self):
        """Get RBI (India) data"""
        try:
            url = "https://dbie.rbi.org.in/DBIEExternal/RBIAPI/KeyHighlights"
            r = self.session.get(url, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # JAPAN BOJ DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_japan_boj(self):
        """Get Bank of Japan data"""
        try:
            url = "https://www.boj.or.jp/en/statistics/outline/exp/index.htm"
            r = self.session.get(url, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # UK BOE DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_uk_boe(self):
        """Get Bank of England data"""
        try:
            url = "https://www.bankofengland.co.uk/boeapps/database/_i_2-1-3-4_3_1-1-1"
            r = self.session.get(url, timeout=10)
            return r.json()
        except:
            return {}
    
    # ─────────────────────────────────────────────────────────────────────────
    # COMMODITY PRICES
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_commodity_prices(self):
        """Get commodity prices from multiple sources"""
        prices = {}
        
        # Gold
        try:
            url = "https://www.gold.org/gold-prices"
            r = self.session.get(url, timeout=10)
            prices['gold'] = {'source': 'gold.org', 'status': 'fetched'}
        except:
            prices['gold'] = {'source': 'gold.org', 'status': 'failed'}
        
        # Silver
        try:
            url = "https://www.silverinstitute.org/silver-price/"
            r = self.session.get(url, timeout=10)
            prices['silver'] = {'source': 'silverinstitute', 'status': 'fetched'}
        except:
            prices['silver'] = {'source': 'silverinstitute', 'status': 'failed'}
        
        return prices
    
    # ─────────────────────────────────────────────────────────────────────────
    # CRYPTO ON-CHAIN DATA
    # ─────────────────────────────────────────────────────────────────────────
    
    def get_crypto_metrics(self, symbol):
        """Get crypto on-chain metrics"""
        metrics = {}
        
        # Glassnode (simplified)
        try:
            url = f"https://api.glassnode.com/v1/metrics/price"
            params = {'a': symbol, 'i': '24h'}
            # In real implementation, would need API key
            metrics['glassnode'] = 'demo'
        except:
            pass
        
        # CoinPaprika
        try:
            url = f"https://api.coinpaprika.com/v1/coins/{symbol.lower()}"
            r = self.session.get(url, timeout=10)
            if r.status_code == 200:
                metrics['coinpaprika'] = r.json()
        except:
            pass
        
        return metrics


# ════════════════════════════════════════════════════════════════════════════
# ADVANCED TECHNICAL INDICATORS MODULE
# ════════════════════════════════════════════════════════════════════════════

class AdvancedIndicators:
    """Advanced technical indicators and oscillators"""
    
    @staticmethod
    def ichimoku_cloud(highs, lows, closes, conversion=9, base=26, span_b=52, displacement=26):
        """Complete Ichimoku Cloud analysis"""
        if len(closes) < span_b:
            return {}
        
        # Tenkan-sen (Conversion Line)
        conversion_highs = highs[-conversion:]
        tenkan = (max(conversion_highs) + min(conversion_highs)) / 2
        
        # Kijun-sen (Base Line)
        base_highs = highs[-base:]
        kijun = (max(base_highs) + min(base_highs)) / 2
        
        # Senkou Span A (Leading Span A)
        senkou_a = (tenkan + kijun) / 2
        
        # Senkou Span B (Leading Span B)
        span_b_highs = highs[-span_b:]
        senkou_b = (max(span_b_highs) + min(span_b_highs)) / 2
        
        # Chikou Span (Lagging Span)
        chikou = closes[-displacement]
        
        # Cloud
        cloud_green = senkou_a > senkou_b
        cloud_top = max(senkou_a, senkou_b)
        cloud_bottom = min(senkou_a, senkou_b)
        
        return {
            'tenkan': tenkan,
            'kijun': kijun,
            'senkou_a': senkou_a,
            'senkou_b': senkou_b,
            'chikou': chikou,
            'cloud_green': cloud_green,
            'cloud_top': cloud_top,
            'cloud_bottom': cloud_bottom,
            'signal': 'bullish' if cloud_green and closes[-1] > cloud_top else 'bearish' if not cloud_green and closes[-1] < cloud_bottom else 'neutral'
        }
    
    @staticmethod
    def wave_trend(highs, lows, closes, eso=10, ebs=13, ebc=21, ebl=34):
        """Wave Trend Oscillator"""
        if len(closes) < ebl:
            return {'wt1': 0, 'wt2': 0, 'signal': 'neutral'}
        
        # ESA (EMA of high+low+close/3)
        esa = sum([(h + l + c) / 3 for h, l, c in zip(highs[-eso:], lows[-eso:], closes[-eso:])]) / eso
        
        # EM (EMA of |esa - ema(esa)|)
        em = 0
        
        # WT1 and WT2
        wt1 = esa - em
        wt2 = sum(wt1[-ebc:]) / ebc
        
        return {'wt1': wt1, 'wt2': wt2, 'signal': 'bullish' if wt1 > wt2 else 'bearish'}
    
    @staticmethod
    def kst_oscillator(prices, roc1=10, roc2=15, roc3=20, roc4=30, sma1=10, sma2=10, sma3=10, sma4=15, signal=9):
        """Know Sure Thing Oscillator"""
        if len(prices) < 30:
            return {'kst': 0, 'signal_line': 0}
        
        # ROC values
        rocma1 = sum([(prices[i] / prices[i-roc1] - 1) * 100 for i in range(roc1, len(prices))]) / (len(prices) - roc1) if len(prices) > roc1 else 0
        rocma2 = sum([(prices[i] / prices[i-roc2] - 1) * 100 for i in range(roc2, len(prices))]) / (len(prices) - roc2) if len(prices) > roc2 else 0
        rocma3 = sum([(prices[i] / prices[i-roc3] - 1) * 100 for i in range(roc3, len(prices))]) / (len(prices) - roc3) if len(prices) > roc3 else 0
        rocma4 = sum([(prices[i] / prices[i-roc4] - 1) * 100 for i in range(roc4, len(prices))]) / (len(prices) - roc4) if len(prices) > roc4 else 0
        
        # KST
        kst = (rocma1 * 1 + rocma2 * 2 + rocma3 * 3 + rocma4 * 4) / 10
        
        # Signal
        signal_line = kst  # Simplified
        
        return {'kst': kst, 'signal_line': signal_line, 'signal': 'bullish' if kst > signal_line else 'bearish'}
    
    @staticmethod
    def detrended_price_oscillator(prices, period=20):
        """Detrended Price Oscillator"""
        if len(prices) < period:
            return {'dpo': 0}
        
        sma = sum(prices[-period:]) / period
        dpo = prices[-period//2] - sma
        
        return {'dpo': dpo}
    
    @staticmethod
    def mass_index(highs, lows, fast=9, slow=25):
        """Mass Index"""
        if len(highs) < slow:
            return {'mass_index': 0}
        
        # Calculate single range
        range_vals = [highs[i] - lows[i] for i in range(-slow, 0)]
        
        # EMA of range
        ema_fast = TechnicalIndicators.ema(range_vals, fast)
        
        # Sum of EMAs
        mass_index = sum([ema_fast] * fast)  # Simplified
        
        return {'mass_index': mass_index, 'signal': 'bulge' if mass_index > 27 else 'drop' if mass_index < 26.5 else 'neutral'}
    
    @staticmethod
    def dpo(prices, period=14):
        """DeMarker Indicator"""
        if len(prices) < period:
            return {'dem': 0}
        
        de_max = []
        de_min = []
        
        for i in range(-period, 0):
            if highs[i] > highs[i-1]:
                de_max.append(highs[i] - highs[i-1])
            else:
                de_max.append(0)
            
            if lows[i] < lows[i-1]:
                de_min.append(lows[i-1] - lows[i])
            else:
                de_min.append(0)
        
        demax = sum(de_max) / period
        demin = sum(de_min) / period
        dem = demax / (demax + demin) if (demax + demin) > 0 else 0.5
        
        return {'dem': dem * 100}
    
    @staticmethod
    def ease_of_movement(highs, lows, volumes, period=14):
        """Ease of Movement"""
        if len(highs) < period:
            return {'eom': 0}
        
        eom = []
        for i in range(-period, 0):
            distance = ((highs[i] + lows[i]) / 2) - ((highs[i-1] + lows[i-1]) / 2)
            box_ratio = (volumes[i] / 1000000) / (highs[i] - lows[i]) if (highs[i] - lows[i]) > 0 else 0
            eom.append(distance / box_ratio if box_ratio != 0 else 0)
        
        return {'eom': sum(eom) / period}
    
    @staticmethod
    def force_index(closes, volumes, period=13):
        """Force Index"""
        if len(closes) < period:
            return {'force': 0}
        
        forces = []
        for i in range(-period, 0):
            force = (closes[i] - closes[i-1]) * volumes[i]
            forces.append(force)
        
        return {'force': sum(forces) / period}
    
    @staticmethod
    def chande_momentum_oscillator(prices, period=14):
        """Chande Momentum Oscillator"""
        if len(prices) < period:
            return {'cmo': 0}
        
        gains = []
        losses = []
        
        for i in range(-period, 0):
            diff = prices[i] - prices[i-1]
            if diff > 0:
                gains.append(diff)
                losses.append(0)
            else:
                gains.append(0)
                losses.append(abs(diff))
        
        cmo = 100 * (sum(gains) - sum(losses)) / (sum(gains) + sum(losses)) if (sum(gains) + sum(losses)) > 0 else 0
        
        return {'cmo': cmo}
    
    @staticmethod
    def qstick(prices, period=14):
        """Qstick Indicator"""
        if len(prices) < period:
            return {'qstick': 0}
        
        qstick = sum([prices[i] - prices[i-1] for i in range(-period, 0)]) / period
        
        return {'qstick': qstick, 'signal': 'bullish' if qstick > 0 else 'bearish'}
    
    @staticmethod
    def tma(prices, period):
        """Triangular Moving Average"""
        sma1 = TechnicalIndicators.sma(prices, period)
        if sma1 is None:
            return None
        # Simplified - would need double smoothing
        return sma1
    
    @staticmethod
    def var(prices, period):
        """Variable Rate Adaptive Moving Average"""
        # Simplified VRAMA implementation
        return TechnicalIndicators.ema(prices, period)
    
    @staticmethod
    def zigzag_prices(highs, lows, threshold=5):
        """ZigZag indicator with pattern recognition"""
        if len(highs) < 10:
            return {'points': [], 'trend': 'neutral'}
        
        points = []
        trend = 'neutral'
        
        # Simplified zigzag
        for i in range(5, len(highs) - 5):
            if highs[i] == max(highs[i-5:i+6]):
                points.append({'type': 'high', 'value': highs[i], 'index': i})
                trend = 'down'
            elif lows[i] == min(lows[i-5:i+6]):
                points.append({'type': 'low', 'value': lows[i], 'index': i})
                trend = 'up'
        
        return {'points': points[-10:], 'trend': trend}
    
    @staticmethod
    def volume_weighted_indicators(prices, volumes):
        """Volume-weighted indicators"""
        if len(prices) < 20:
            return {}
        
        # VWAP
        vwap = TechnicalIndicators.vwap(prices[-20:], prices[-20:], prices[-20:], volumes[-20:])
        
        # VWMA
        vwma = TechnicalIndicators.vwma(prices, volumes, 20)
        
        # Volume weighted price trend
        vwpt = sum(p * v for p, v in zip(prices[-10:], volumes[-10:])) / sum(volumes[-10:])
        
        return {'vwap': vwap, 'vwma': vwma, 'vwpt': vwpt}


# ════════════════════════════════════════════════════════════════════════════
# MARKET STRUCTURE ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class MarketStructureAnalyzer:
    """Advanced market structure and swing analysis"""
    
    @staticmethod
    def identify_swings(highs, lows, lookback=5):
        """Identify swing highs and lows"""
        swing_highs = []
        swing_lows = []
        
        for i in range(lookback, len(highs) - lookback):
            # Check for swing high
            if highs[i] == max(highs[i-lookback:i+lookback+1]):
                swing_highs.append({'index': i, 'value': highs[i], 'strength': i / len(highs)})
            
            # Check for swing low
            if lows[i] == min(lows[i-lookback:i+lookback+1]):
                swing_lows.append({'index': i, 'value': lows[i], 'strength': i / len(lows)})
        
        return {'swing_highs': swing_highs[-10:], 'swing_lows': swing_lows[-10:]}
    
    @staticmethod
    def detect_trend_lines(highs, lows, prices):
        """Detect trend lines"""
        if len(prices) < 20:
            return {'trend_line': 'neutral'}
        
        # Simple trend line using recent highs/lows
        recent_highs = [h for i, h in enumerate(highs[-20:]) if h == max(highs[max(0,i-5):i+6])]
        recent_lows = [l for i, l in enumerate(lows[-20:]) if l == min(lows[max(0,i-5):i+6])]
        
        if len(recent_highs) >= 2 and recent_highs[-1] > recent_highs[-2]:
            return {'trend_line': 'uptrend', 'slope': (recent_highs[-1] - recent_highs[-2]) / 2}
        elif len(recent_lows) >= 2 and recent_lows[-1] < recent_lows[-2]:
            return {'trend_line': 'downtrend', 'slope': (recent_lows[-1] - recent_lows[-2]) / 2}
        
        return {'trend_line': 'sideways', 'slope': 0}
    
    @staticmethod
    def calculate_market_breadth(prices_list):
        """Calculate market breadth"""
        if not prices_list:
            return {'breadth': 0, 'advance_decline': 0}
        
        advancing = sum(1 for p in prices_list if len(p) > 10 and p[-1] > p[-10])
        declining = sum(1 for p in prices_list if len(p) > 10 and p[-1] < p[-10])
        
        total = len(prices_list)
        breadth = (advancing - declining) / total * 100 if total > 0 else 0
        
        return {
            'breadth': breadth,
            'advancing': advancing,
            'declining': declining,
            'neutral': total - advancing - declining,
            'signal': 'strong_bullish' if breadth > 30 else 'bullish' if breadth > 10 else 'bearish' if breadth < -10 else 'strong_bearish' if breadth < -30 else 'neutral'
        }
    
    @staticmethod
    def detect_support_resistance(highs, lows, prices, window=20):
        """Detect support and resistance zones"""
        if len(prices) < window:
            return {'support': [], 'resistance': []}
        
        # Cluster recent lows for support
        lows_window = sorted(lows[-window:])
        support_levels = [lows_window[i] for i in range(0, len(lows_window), len(lows_window)//3)]
        
        # Cluster recent highs for resistance
        highs_window = sorted(highs[-window:], reverse=True)
        resistance_levels = [highs_window[i] for i in range(0, len(highs_window), len(highs_window)//3)]
        
        return {
            'support': support_levels[:3],
            'resistance': resistance_levels[:3],
            'current_position': (prices[-1] - min(lows_window)) / (max(highs_window) - min(lows_window)) if max(highs_window) > min(lows_window) else 0.5
        }
    
    @staticmethod
    def fibonacci_retracement_levels(high, low):
        """Calculate Fibonacci retracement levels"""
        diff = high - low
        
        return {
            'level_0': high,
            'level_236': high - diff * 0.236,
            'level_382': high - diff * 0.382,
            'level_500': high - diff * 0.500,
            'level_618': high - diff * 0.618,
            'level_786': high - diff * 0.786,
            'level_100': low
        }
    
    @staticmethod
    def calculate_fibonacci_time_extensions(prices):
        """Fibonacci time zone analysis"""
        if len(prices) < 34:
            return {'time_zones': []}
        
        # Simplified - would identify swing points
        return {'time_zones': [len(prices) + 5, len(prices) + 8, len(prices) + 13]}
    
    @staticmethod
    def detect_price_channels(highs, lows, prices):
        """Detect ascending/descending channels"""
        if len(prices) < 20:
            return {'channel': 'neutral'}
        
        # Linear regression for channel
        # Simplified
        high_trend = highs[-10][-1] - highs[-10][0]
        low_trend = lows[-10][-1] - lows[-10][0]
        
        if high_trend > 0 and low_trend > 0:
            return {'channel': 'ascending', 'slope': (high_trend + low_trend) / 2}
        elif high_trend < 0 and low_trend < 0:
            return {'channel': 'descending', 'slope': (high_trend + low_trend) / 2}
        
        return {'channel': 'horizontal', 'slope': 0}
    
    @staticmethod
    def identify_market_cycles(prices, window=50):
        """Identify market cycles"""
        if len(prices) < window:
            return {'phase': 'unknown', 'position': 0}
        
        # Simplified cycle analysis
        avg_price = sum(prices[-window:]) / window
        position = (prices[-1] - min(prices[-window:])) / (max(prices[-window:]) - min(prices[-window:])) if max(prices[-window:]) > min(prices[-window:]) else 0.5
        
        if position < 0.25:
            phase = 'accumulation'
        elif position < 0.5:
            phase = 'markup'
        elif position < 0.75:
            phase = 'distribution'
        else:
            phase = 'markdown'
        
        return {'phase': phase, 'position': position * 100}


# ════════════════════════════════════════════════════════════════════════════
# SENTIMENT AND NEWS ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class SentimentNewsAnalyzer:
    """Sentiment analysis from news and social media"""
    
    @staticmethod
    def analyze_crypto_sentiment(symbol):
        """Analyze crypto sentiment from multiple sources"""
        sentiment = {
            'overall': 'neutral',
            'score': 50,
            'sources': {}
        }
        
        # CoinGecko sentiment
        try:
            url = f"https://api.coingecko.com/api/v3/coins/{symbol.lower()}/market_chart"
            r = requests.get(url, timeout=10)
            if r.status_code == 200:
                sentiment['sources']['coingecko'] = 'available'
        except:
            pass
        
        # Alternative.me sentiment
        try:
            url = "https://alternative.me/crypto/fear-and-greed-index.json"
            r = requests.get(url, timeout=10)
            if r.status_code == 200:
                data = r.json()
                if 'data' in data:
                    sentiment['sources']['alternative_me'] = data['data']
        except:
            pass
        
        return sentiment
    
    @staticmethod
    def analyze_market_sentiment(prices, volumes):
        """General market sentiment analysis"""
        if len(prices) < 14:
            return {'sentiment': 'neutral', 'score': 50}
        
        # RSI-based sentiment
        rsi = TechnicalIndicators.rsi(prices)
        
        # Volume trend
        vol_trend = sum(volumes[-7:]) / sum(volumes[-14:-7]) if sum(volumes[-14:-7]) > 0 else 1
        
        # Price momentum
        momentum = (prices[-1] - prices[-7]) / prices[-7] * 100
        
        # Combined score
        score = 50 + (50 - rsi) * 0.5 + momentum * 2
        
        if score < 25:
            sentiment = 'extreme_fear'
        elif score < 40:
            sentiment = 'fear'
        elif score < 60:
            sentiment = 'neutral'
        elif score < 75:
            sentiment = 'greed'
        else:
            sentiment = 'extreme_greed'
        
        return {'sentiment': sentiment, 'score': score, 'rsi': rsi, 'momentum': momentum}
    
    @staticmethod
    def calculate_sentiment_divergence(prices, sentiment_data):
        """Detect sentiment-price divergence"""
        if len(prices) < 10 or not sentiment_data:
            return 'none'
        
        price_change = prices[-1] - prices[-10]
        
        # If price up but sentiment down = bearish divergence
        if price_change > 0 and sentiment_data.get('score', 50) < 40:
            return 'bearish_divergence'
        
        # If price down but sentiment up = bullish divergence
        if price_change < 0 and sentiment_data.get('score', 50) > 60:
            return 'bullish_divergence'
        
        return 'none'
    
    @staticmethod
    def social_media_mentions(symbol):
        """Track social media mentions (simplified)"""
        mentions = {
            'twitter': 0,
            'reddit': 0,
            'telegram': 0,
            'total': 0
        }
        
        # Would integrate with social media APIs in real implementation
        return mentions


# ════════════════════════════════════════════════════════════════════════════
# OPTIONS AND DERIVATIVES MODULE
# ════════════════════════════════════════════════════════════════════════════

class OptionsAnalyzer:
    """Options and derivatives analysis"""
    
    @staticmethod
    def calculate_implied_volatility(prices, time_to_expiry=30):
        """Calculate implied volatility (simplified)"""
        if len(prices) < 30:
            return 0
        
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        std_dev = (sum((r - sum(returns)/len(returns))**2 for r in returns) / len(returns)) ** 0.5
        iv = std_dev * (252 ** 0.5) * 100
        
        return iv
    
    @staticmethod
    def put_call_ratio(volume_data):
        """Calculate Put/Call ratio"""
        if not volume_data or 'puts' not in volume_data or 'calls' not in volume_data:
            return 1.0
        
        puts = volume_data.get('puts', 0)
        calls = volume_data.get('calls', 0)
        
        return puts / calls if calls > 0 else 1.0
    
    @staticmethod
    def options_gamma_exposure(strike_prices, gamma_values):
        """Calculate options gamma exposure"""
        total_gamma = sum(g * s for g, s in zip(gamma_values, strike_prices))
        
        return {
            'total_gamma': total_gamma,
            'direction': 'long_gamma' if total_gamma > 0 else 'short_gamma'
        }
    
    @staticmethod
    def max_pain(strike_prices, open_interest):
        """Calculate Max Pain (simplified)"""
        if not strike_prices or not open_interest:
            return 0
        
        pain_by_strike = {}
        for strike, oi in zip(strike_prices, open_interest):
            total_pain = 0
            for s, o in zip(strike_prices, open_interest):
                if s > strike:
                    total_pain += (s - strike) * o
                else:
                    total_pain += (strike - s) * o
            pain_by_strike[strike] = total_pain
        
        max_pain = min(pain_by_strike, key=pain_by_strike.get)
        return max_pain
    
    @staticmethod
    def calculate_delta_neutral(prices, option_delta):
        """Calculate delta neutral position"""
        shares_needed = -option_delta
        
        return {
            'shares': shares_needed,
            'option_delta': option_delta,
            'hedge_ratio': abs(shares_needed) / 100 if shares_needed != 0 else 0
        }


# ════════════════════════════════════════════════════════════════════════════
# CORRELATION AND COINTEGRATION MODULE
# ════════════════════════════════════════════════════════════════════════════

class CorrelationAnalyzer:
    """Asset correlation and cointegration analysis"""
    
    @staticmethod
    def calculate_correlation(price_series1, price_series2):
        """Calculate Pearson correlation"""
        if len(price_series1) != len(price_series2) or len(price_series1) < 2:
            return 0
        
        # Calculate returns
        returns1 = [price_series1[i] / price_series1[i-1] - 1 for i in range(1, len(price_series1))]
        returns2 = [price_series2[i] / price_series2[i-1] - 1 for i in range(1, len(price_series2))]
        
        # Mean
        mean1 = sum(returns1) / len(returns1)
        mean2 = sum(returns2) / len(returns2)
        
        # Correlation
        numerator = sum((r1 - mean1) * (r2 - mean2) for r1, r2 in zip(returns1, returns2))
        denominator = ((sum((r - mean1)**2 for r in returns1)) ** 0.5) * ((sum((r - mean2)**2 for r in returns2)) ** 0.5)
        
        return numerator / denominator if denominator != 0 else 0
    
    @staticmethod
    def find_cointegrated_pairs(price_data_dict):
        """Find cointegrated pairs"""
        pairs = []
        symbols = list(price_data_dict.keys())
        
        for i in range(len(symbols)):
            for j in range(i+1, len(symbols)):
                corr = CorrelationAnalyzer.calculate_correlation(
                    price_data_dict[symbols[i]],
                    price_data_dict[symbols[j]]
                )
                
                if abs(corr) > 0.7:
                    pairs.append({
                        'symbol1': symbols[i],
                        'symbol2': symbols[j],
                        'correlation': corr,
                        'type': 'positive' if corr > 0 else 'negative'
                    })
        
        return sorted(pairs, key=lambda x: abs(x['correlation']), reverse=True)
    
    @staticmethod
    def calculate_beta(asset_returns, market_returns):
        """Calculate beta"""
        if len(asset_returns) != len(market_returns) or len(asset_returns) < 2:
            return 1.0
        
        # Covariance / Variance
        mean_asset = sum(asset_returns) / len(asset_returns)
        mean_market = sum(market_returns) / len(market_returns)
        
        covariance = sum((a - mean_asset) * (m - mean_market) for a, m in zip(asset_returns, market_returns))
        variance = sum((m - mean_market) ** 2 for m in market_returns)
        
        return covariance / variance if variance != 0 else 1.0
    
    @staticmethod
    def portfolio_correlation_matrix(prices_dict):
        """Create correlation matrix for portfolio"""
        matrix = {}
        symbols = list(prices_dict.keys())
        
        for s1 in symbols:
            matrix[s1] = {}
            for s2 in symbols:
                if s1 == s2:
                    matrix[s1][s2] = 1.0
                else:
                    corr = CorrelationAnalyzer.calculate_correlation(
                        prices_dict[s1],
                        prices_dict[s2]
                    )
                    matrix[s1][s2] = round(corr, 3)
        
        return matrix


# ════════════════════════════════════════════════════════════════════════════
# SEASONALITY AND CYCLE ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class SeasonalityAnalyzer:
    """Seasonal patterns and cyclical analysis"""
    
    @staticmethod
    def analyze_monthly_returns(prices):
        """Analyze monthly returns seasonality"""
        if len(prices) < 365:
            return {}
        
        # Would need timestamps to properly group by month
        # Simplified
        monthly_returns = {}
        
        return monthly_returns
    
    @staticmethod
    def detect_seasonal_patterns(prices):
        """Detect seasonal patterns"""
        if len(prices) < 365:
            return {'pattern': 'insufficient_data'}
        
        # Q1 - usually strong for stocks
        # Q4 - usually strong for stocks
        # Summer - usually weaker
        
        return {'pattern': 'typical_seasonal', 'best_months': ['Nov', 'Dec', 'Jan'], 'worst_months': ['Jun', 'Jul', 'Aug']}
    
    @staticmethod
    def identify_elliot_wave(prices):
        """Identify Elliot Wave patterns (simplified)"""
        if len(prices) < 100:
            return {'wave': 'unknown'}
        
        # Simplified - would need more sophisticated analysis
        return {'wave': 'impulse', 'stage': 'wave_3'}
    
    @staticmethod
    def calculate_cycle_period(prices):
        """Calculate dominant cycle period"""
        if len(prices) < 50:
            return {'period': 0, 'strength': 0}
        
        # Simplified - would use spectral analysis
        return {'period': 20, 'strength': 0.6}


# ════════════════════════════════════════════════════════════════════════════
# ADDITIONAL CATEGORIES AND SYMBOLS
# ════════════════════════════════════════════════════════════════════════════

# CRYPTO - DeFi
CRYPTO_DEFI = [
    "UNIUSDT", "AAVEUSDT", "CRVUSDT", "COMPUSDT", "MKRUSDT", "SNXUSDT", 
    "YFIUSDT", "SUSHIUSDT", "BALUSDT", "ZRXUSDT", "1INCHUSDT", "RENBTC"
]

# CRYPTO - Exchange Tokens
CRYPTO_EXCHANGE = [
    "BNBUSDT", "OKBUSDT", "HTUSDT", "LEOUSDT", "KCSUSDT", "FTTUSDT"
]

# CRYPTO - Privacy
CRYPTO_PRIVACY = [
    "XMRUSDT", "ZECUSDT", "DASHUSDT", "ZENUSDT", "ARRRUSDT", "RVNUSDT"
]

# CRYPTO - Storage
CRYPTO_STORAGE = [
    "FILUSDT", "STORJUSDT", "ARUSDT", "SIAUSDT", "SCUSDT"
]

# CRYPTO - Oracle
CRYPTO_ORACLE = [
    "LINKUSDT", "BANDUSDT", "TRBUSDT", "API3USDT", "DOSUSDT"
]

# CRYPTO - Gaming/NFT
CRYPTO_GAMING = [
    "ENJUSDT", "AXSUSDT", "MANAUSDT", "SANDUSDT", "APEUSDT", "GALAUSDT", 
    "AXSOLD", "DECUSDT", "TLMUSDT", "ILVUSDT"
]

# STOCKS - Tech Giants
STOCKS_TECH = [
    "AAPL", "MSFT", "GOOGL", "AMZN", "META", "NVDA", "TSLA", "AMD", "INTC", "CRM"
]

# STOCKS - Finance
STOCKS_FINANCE = [
    "JPM", "BAC", "WFC", "GS", "MS", "C", "BLK", "SCHW", "AXP", "V"
]

# STOCKS - Healthcare
STOCKS_HEALTH = [
    "JNJ", "PFE", "UNH", "ABBV", "MRK", "LLY", "TMO", "ABT", "DHR", "BMY"
]

# STOCKS - Energy
STOCKS_ENERGY = [
    "XOM", "CVX", "COP", "SLB", "EOG", "MPC", "VLO", "PSX", "OXY", "HAL"
]

# STOCKS - Consumer
STOCKS_CONSUMER = [
    "WMT", "PG", "KO", "PEP", "COST", "HD", "MCD", "NKE", "SBUX", "TGT"
]

# STOCKS - Industrial
STOCKS_INDUSTRIAL = [
    "BA", "CAT", "GE", "MMM", "HON", "UPS", "FDX", "LMT", "RTX", "DE"
]

# STOCKS - REITs
STOCKS_REITS = [
    "AMT", "PLD", "CCI", "EQIX", "PSA", "SPG", "O", "WELL", "DLR", "VICI"
]

# FOREX - Majors
FOREX_MAJORS = [
    "EURUSD", "GBPUSD", "USDJPY", "USDCHF", "AUDUSD", "USDCAD", "NZDUSD"
]

# FOREX - Minors
FOREX_MINORS = [
    "EURGBP", "EURJPY", "GBPJPY", "EURCHF", "AUDNZD", "CADJPY", "NZDJPY"
]

# FOREX - Exotics
FOREX_EXOTICS = [
    "USDTRY", "USDZAR", "USDMXN", "USDSEK", "USDNOK", "USDPLN", "USDHUF"
]

# CRYPTO - Layer 2
CRYPTO_LAYER2 = [
    "MATICUSDT", "ARBUSDT", "OPUSDT", "ZKSUSDT", "IMXUSDT", "DYDXUSDT", "ROSEUSDT"
]

# CRYPTO - AI/Compute
CRYPTO_AI = [
    "RNDRUSDT", "FETUSDT", "AGIXUSDT", "OCEANUSDT", "COTIUSDT", "GRTUSDT"
]

# METALS
METALS = [
    "GC=F", "SI=F", "PL=F", "PA=F", "HG=F",  # Gold, Silver, Platinum, Palladium, Copper
    "XAUUSD", "XAGUSD"  # Spot metals
]

# ENERGY
ENERGY = [
    "CL=F", "NG=F", "RB=F", "HO=F", "BZ=F",  # Oil, Gasoline, Heating Oil, Brent
    "WTI", "BRENT"
]

# AGRICULTURE
AGRICULTURE = [
    "ZC=F", "ZS=F", "ZW=F", "KE=F",  # Corn, Soybeans, Wheat, Kansas Wheat
    "LE=F", "HE=F", "LC=F", "FC=F"  # Live Cattle, Lean Hogs, Feeder Cattle
]

# SOFT COMMODITIES
SOFT_COMMODITIES = [
    "KC=F", "CT=F", "SB=F", "CC=F", "OJ=F", "Lumber"  # Coffee, Cotton, Sugar, Cocoa, Orange Juice
]

# INDICES - US
INDICES_US = [
    "^GSPC", "^DJI", "^IXIC", "^RUT", "^VIX"  # S&P500, Dow, NASDAQ, Russell, VIX
]

# INDICES - INTERNATIONAL
INDICES_INTL = [
    "^STOXX50E", "^N100", "^FTSEMIB", "^GDAXI", "^N225"  # Euro Stoxx, Euronext, FTSE MIB, DAX, Nikkei
]

# CRYPTO - Meme Coins
CRYPTO_MEME = [
    "DOGEUSDT", "SHIBUSDT", "PEPEUSDT", "WIFUSDT", "BONKUSDT", "FLOKIUSDT"
]

# BOND YIELDS
BONDS = [
    "US10Y", "US2Y", "US30Y", "DE10Y", "GB10Y", "JP10Y"  # 10Y, 2Y, 30Y US, German, UK, Japan
]


# ════════════════════════════════════════════════════════════════════════════
# EXTENDED PORTFOLIO MANAGEMENT MODULE
# ════════════════════════════════════════════════════════════════════════════

class PortfolioManager:
    """Advanced portfolio management and optimization"""
    
    @staticmethod
    def calculate_entropy_diversity(returns_dict):
        """Calculate portfolio entropy for diversity measurement"""
        if not returns_dict:
            return 0
        
        total_variance = sum(sum(r ** 2 for r in returns) for returns in returns_dict.values())
        
        # Shannon entropy
        probs = [sum(r ** 2 for r in returns) / total_variance for returns in returns_dict.values()]
        entropy = -sum(p * math.log(p) if p > 0 else 0 for p in probs)
        
        return entropy
    
    @staticmethod
    def risk_parity_portfolio(volatility_dict):
        """Calculate risk parity portfolio weights"""
        if not volatility_dict:
            return {}
        
        # Inverse volatility weighting
        inv_vol = {k: 1 / v if v > 0 else 0 for k, v in volatility_dict.items()}
        total = sum(inv_vol.values())
        
        weights = {k: v / total * 100 for k, v in inv_vol.items()}
        
        return weights
    
    @staticmethod
    def black_litterman_view(port_weights, implied_returns, views, tau=0.05):
        """Black-Litterman portfolio optimization"""
        if not views or not implied_returns:
            return port_weights
        
        # Blended views with prior
        adjusted_views = {}
        for asset, view_return in views.items():
            if asset in implied_returns:
                adjusted_views[asset] = (1 - tau) * implied_returns[asset] + tau * view_return
        
        # Calculate weights (simplified)
        adjusted_weights = {}
        total_return = sum(adjusted_views.values())
        
        for asset, ret in adjusted_views.items():
            adjusted_weights[asset] = (ret / total_return) * 100 if total_return != 0 else 0
        
        return adjusted_weights
    
    @staticmethod
    def calculate_ulcer_index(prices):
        """Calculate Ulcer Index (downside risk)"""
        if len(prices) < 2:
            return 0
        
        # Calculate drawdown series
        peak = prices[0]
        drawdowns = []
        
        for price in prices:
            if price > peak:
                peak = price
            dd = ((peak - price) / peak) * 100
            drawdowns.append(dd ** 2)
        
        ulcer = (sum(drawdowns) / len(drawdowns)) ** 0.5
        
        return ulcer
    
    @staticmethod
    def calculate_gain_to_pain_ratio(prices):
        """Calculate Gain to Pain Ratio"""
        if len(prices) < 2:
            return 0
        
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        
        total_return = sum(returns)
        pain = sum(abs(r) for r in returns if r < 0)
        
        return total_return / pain if pain > 0 else 0
    
    @staticmethod
    def omega_ratio(prices, threshold=0):
        """Calculate Omega Ratio"""
        if len(prices) < 2:
            return 0
        
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        
        gains = sum(r - threshold for r in returns if r > threshold)
        losses = sum(threshold - r for r in returns if r < threshold)
        
        return gains / losses if losses > 0 else 0
    
    @staticmethod
    def tail_ratio(prices):
        """Calculate Tail Ratio (95th / 5th percentile)"""
        if len(prices) < 20:
            return 1
        
        returns = sorted([prices[i] / prices[i-1] - 1 for i in range(1, len(prices))])
        
        p95 = returns[int(len(returns) * 0.95)] if len(returns) > 20 else returns[-1]
        p5 = returns[int(len(returns) * 0.05)] if len(returns) > 20 else returns[0]
        
        return abs(p95) / abs(p5) if p5 != 0 else 1
    
    @staticmethod
    def skewness(prices):
        """Calculate Skewness of returns"""
        if len(prices) < 3:
            return 0
        
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        
        mean = sum(returns) / len(returns)
        std = (sum((r - mean) ** 2 for r in returns) / len(returns)) ** 0.5
        
        if std == 0:
            return 0
        
        skew = sum(((r - mean) / std) ** 3 for r in returns) / len(returns)
        
        return skew
    
    @staticmethod
    def kurtosis(prices):
        """Calculate Kurtosis of returns"""
        if len(prices) < 4:
            return 0
        
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        
        mean = sum(returns) / len(returns)
        std = (sum((r - mean) ** 2 for r in returns) / len(returns)) ** 0.5
        
        if std == 0:
            return 0
        
        kurt = sum(((r - mean) / std) ** 4 for r in returns) / len(returns) - 3
        
        return kurt
    
    @staticmethod
    def information_ratio(prices, benchmark):
        """Calculate Information Ratio"""
        if len(prices) < 2 or len(benchmark) < 2:
            return 0
        
        asset_returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        bench_returns = [benchmark[i] / benchmark[i-1] - 1 for i in range(1, len(benchmark))]
        
        # Align lengths
        min_len = min(len(asset_returns), len(bench_returns))
        asset_returns = asset_returns[-min_len:]
        bench_returns = bench_returns[-min_len:]
        
        active_returns = [a - b for a, b in zip(asset_returns, bench_returns)]
        
        mean_active = sum(active_returns) / len(active_returns)
        tracking_error = (sum((r - mean_active) ** 2 for r in active_returns) / len(active_returns)) ** 0.5
        
        return mean_active / tracking_error if tracking_error > 0 else 0
    
    @staticmethod
    def treynor_ratio(prices, benchmark, risk_free=0.02):
        """Calculate Treynor Ratio"""
        if len(prices) < 2 or len(benchmark) < 2:
            return 0
        
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        bench_returns = [benchmark[i] / benchmark[i-1] - 1 for i in range(1, len(benchmark))]
        
        # Calculate beta
        mean_returns = sum(returns) / len(returns)
        mean_bench = sum(bench_returns) / len(bench_returns)
        
        covariance = sum((r - mean_returns) * (b - mean_bench) for r, b in zip(returns, bench_returns))
        variance = sum((b - mean_bench) ** 2 for b in bench_returns)
        
        beta = covariance / variance if variance != 0 else 1
        
        excess_return = sum(returns) / len(returns) - risk_free
        
        return excess_return / beta if beta != 0 else 0
    
    @staticmethod
    def calculate_var_cvar(prices, confidence=0.95):
        """Calculate VaR and CVaR"""
        if len(prices) < 30:
            return 0, 0
        
        returns = sorted([prices[i] / prices[i-1] - 1 for i in range(1, len(prices))])
        
        idx = int((1 - confidence) * len(returns))
        var = abs(returns[idx]) if idx < len(returns) else 0
        
        tail_returns = returns[:idx] if idx > 0 else returns
        cvar = abs(sum(tail_returns) / len(tail_returns)) if tail_returns else var
        
        return var * 100, cvar * 100
    
    @staticmethod
    def max_drawdown_duration(prices):
        """Calculate max drawdown and duration"""
        if len(prices) < 2:
            return 0, 0
        
        peak = prices[0]
        max_dd = 0
        max_duration = 0
        
        current_peak = prices[0]
        current_duration = 0
        
        for price in prices:
            if price > current_peak:
                current_peak = price
                current_duration = 0
            
            dd = (current_peak - price) / current_peak * 100
            
            if dd > max_dd:
                max_dd = dd
                max_duration = current_duration
            
            current_duration += 1
        
        return max_dd, max_duration
    
    @staticmethod
    def calculate_recovery_time(prices):
        """Calculate average recovery time from drawdowns"""
        if len(prices) < 2:
            return 0
        
        # Simplified - would track actual recovery periods
        return len(prices) / 10  # Approximate
    
    @staticmethod
    def portfolio_turnover(positions_history):
        """Calculate portfolio turnover"""
        if len(positions_history) < 2:
            return 0
        
        total_turnover = 0
        for i in range(1, len(positions_history)):
            prev = positions_history[i-1]
            curr = positions_history[i]
            
            turnover = sum(abs(curr.get(s, 0) - prev.get(s, 0)) for s in set(curr.keys()) | set(prev.keys()))
            total_turnover += turnover
        
        return total_turnover / len(positions_history)


# ════════════════════════════════════════════════════════════════════════════
# BACKTESTING MODULE
# ════════════════════════════════════════════════════════════════════════════

class Backtester:
    """Backtesting engine for trading strategies"""
    
    def __init__(self, initial_capital=100000, commission=0.001, slippage=0.0005):
        self.initial_capital = initial_capital
        self.commission = commission
        self.slippage = slippage
    
    def run_backtest(self, prices, signals):
        """Run simple backtest"""
        capital = self.initial_capital
        position = 0
        trades = []
        equity_curve = [capital]
        
        for i in range(1, len(prices)):
            current_price = prices[i]
            
            # Check for signals
            if i < len(signals) and signals[i]:
                signal = signals[i]
                
                if signal == 'BUY' and position == 0:
                    # Buy
                    shares = int(capital / current_price)
                    cost = shares * current_price * (1 + self.commission + self.slippage)
                    
                    if cost <= capital:
                        position = shares
                        capital -= cost
                        trades.append({'type': 'BUY', 'price': current_price, 'shares': shares, 'date': i})
                
                elif signal == 'SELL' and position > 0:
                    # Sell
                    proceeds = position * current_price * (1 - self.commission - self.slippage)
                    capital += proceeds
                    trades.append({'type': 'SELL', 'price': current_price, 'shares': position, 'date': i})
                    position = 0
            
            # Update equity
            equity = capital + position * current_price
            equity_curve.append(equity)
        
        # Close final position
        if position > 0:
            proceeds = position * prices[-1] * (1 - self.commission - self.slippage)
            capital += proceeds
            position = 0
        
        # Calculate metrics
        total_return = (capital - self.initial_capital) / self.initial_capital * 100
        winning_trades = [t for t in trades if t['type'] == 'SELL' and t['price'] > prices[t['date'] - 5]
        win_rate = len(winning_trades) / (len(trades) / 2) * 100 if len(trades) > 0 else 0
        
        return {
            'total_return': total_return,
            'final_capital': capital,
            'total_trades': len(trades),
            'win_rate': win_rate,
            'equity_curve': equity_curve,
            'trades': trades
        }
    
    @staticmethod
    def calculate_sharpe_from_equity(equity_curve):
        """Calculate Sharpe from equity curve"""
        if len(equity_curve) < 2:
            return 0
        
        returns = [equity_curve[i] / equity_curve[i-1] - 1 for i in range(1, len(equity_curve))]
        
        avg_return = sum(returns) / len(returns) * 252
        std = (sum((r - sum(returns)/len(returns)) ** 2 for r in returns) / len(returns)) ** 0.5 * (252 ** 0.5)
        
        return avg_return / std if std > 0 else 0
    
    @staticmethod
    def calculate_max_drawdown_from_equity(equity_curve):
        """Calculate max drawdown from equity curve"""
        if len(equity_curve) < 2:
            return 0
        
        peak = equity_curve[0]
        max_dd = 0
        
        for equity in equity_curve:
            if equity > peak:
                peak = equity
            dd = (peak - equity) / peak * 100
            if dd > max_dd:
                max_dd = dd
        
        return max_dd


# ════════════════════════════════════════════════════════════════════════════
# SCREENER MODULE
# ════════════════════════════════════════════════════════════════════════════

class MarketScreener:
    """Market screening for opportunities"""
    
    @staticmethod
    def screen_for_momentum(prices_list, lookback=20, threshold=5):
        """Screen for momentum stocks"""
        momentum_stocks = []
        
        for symbol, prices in prices_list.items():
            if len(prices) < lookback:
                continue
            
            # Price momentum
            momentum = (prices[-1] - prices[-lookback]) / prices[-lookback] * 100
            
            # Volume momentum
            vol_momentum = 0  # Would need volume data
            
            if momentum > threshold:
                momentum_stocks.append({
                    'symbol': symbol,
                    'momentum': momentum,
                    'volume_momentum': vol_momentum,
                    'score': momentum + vol_momentum
                })
        
        return sorted(momentum_stocks, key=lambda x: x['score'], reverse=True)
    
    @staticmethod
    def screen_for_value(prices, pe_ratios, pb_ratios):
        """Screen for value stocks"""
        value_stocks = []
        
        for symbol in pe_ratios:
            if symbol in pb_ratios and symbol in prices:
                pe = pe_ratios[symbol]
                pb = pb_ratios[symbol]
                
                if pe > 0 and pe < 15 and pb > 0 and pb < 2:
                    value_stocks.append({
                        'symbol': symbol,
                        'pe': pe,
                        'pb': pb,
                        'score': (15 - pe) / 15 * 50 + (2 - pb) / 2 * 50
                    })
        
        return sorted(value_stocks, key=lambda x: x['score'], reverse=True)
    
    @staticmethod
    def screen_for_growth(prices, earnings_growth):
        """Screen for growth stocks"""
        growth_stocks = []
        
        for symbol, growth in earnings_growth.items():
            if symbol in prices and growth > 20:
                growth_stocks.append({
                    'symbol': symbol,
                    'growth': growth,
                    'score': growth
                })
        
        return sorted(growth_stocks, key=lambda x: x['score'], reverse=True)
    
    @staticmethod
    def screen_for_dividends(dividend_yield, payout_ratio):
        """Screen for dividend stocks"""
        div_stocks = []
        
        for symbol, dy in dividend_yield.items():
            if symbol in payout_ratio:
                pr = payout_ratio[symbol]
                
                if dy > 3 and pr < 60:  # Good yield, sustainable payout
                    div_stocks.append({
                        'symbol': symbol,
                        'yield': dy,
                        'payout': pr,
                        'score': dy * (100 - pr) / 100
                    })
        
        return sorted(div_stocks, key=lambda x: x['score'], reverse=True)
    
    @staticmethod
    def screen_for_low_volatility(prices_dict, window=20):
        """Screen for low volatility stocks"""
        low_vol = []
        
        for symbol, prices in prices_dict.items():
            if len(prices) < window:
                continue
            
            returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
            volatility = (sum((r - sum(returns)/len(returns)) ** 2 for r in returns) / len(returns)) ** 0.5 * (252 ** 0.5)
            
            if volatility < 20:  # Annualized volatility < 20%
                low_vol.append({
                    'symbol': symbol,
                    'volatility': volatility,
                    'score': 30 - volatility  # Lower volatility = higher score
                })
        
        return sorted(low_vol, key=lambda x: x['score'], reverse=True)
    
    @staticmethod
    def screen_for_high_volume(prices_dict, volume_dict, threshold=2):
        """Screen for high volume stocks"""
        high_vol = []
        
        for symbol in prices_dict:
            if symbol in volume_dict:
                avg_vol = sum(volume_dict[symbol][-20:]) / 20
                current_vol = volume_dict[symbol][-1]
                
                if current_vol > avg_vol * threshold:
                    high_vol.append({
                        'symbol': symbol,
                        'volume_ratio': current_vol / avg_vol,
                        'score': current_vol / avg_vol * 50
                    })
        
        return sorted(high_vol, key=lambda x: x['volume_ratio'], reverse=True)


# ════════════════════════════════════════════════════════════════════════════
# ALERTS MODULE
# ════════════════════════════════════════════════════════════════════════════

class AlertManager:
    """Manage trading alerts and notifications"""
    
    def __init__(self):
        self.active_alerts = []
    
    def create_price_alert(self, symbol, price, direction, callback=None):
        """Create price alert"""
        alert = {
            'id': len(self.active_alerts),
            'type': 'price',
            'symbol': symbol,
            'target_price': price,
            'direction': direction,  # 'above' or 'below'
            'active': True,
            'callback': callback,
            'created_at': datetime.now().isoformat()
        }
        self.active_alerts.append(alert)
        return alert['id']
    
    def create_indicator_alert(self, symbol, indicator, threshold, direction):
        """Create indicator alert"""
        alert = {
            'id': len(self.active_alerts),
            'type': 'indicator',
            'symbol': symbol,
            'indicator': indicator,
            'threshold': threshold,
            'direction': direction,
            'active': True,
            'created_at': datetime.now().isoformat()
        }
        self.active_alerts.append(alert)
        return alert['id']
    
    def create_pattern_alert(self, symbol, pattern_type):
        """Create pattern alert"""
        alert = {
            'id': len(self.active_alerts),
            'type': 'pattern',
            'symbol': symbol,
            'pattern': pattern_type,
            'active': True,
            'created_at': datetime.now().isoformat()
        }
        self.active_alerts.append(alert)
        return alert['id']
    
    def check_alerts(self, market_data):
        """Check active alerts against current market data"""
        triggered = []
        
        for alert in self.active_alerts:
            if not alert['active']:
                continue
            
            if alert['type'] == 'price':
                current_price = market_data.get(alert['symbol'], {}).get('price', 0)
                
                if alert['direction'] == 'above' and current_price >= alert['target_price']:
                    triggered.append(alert)
                    alert['active'] = False
                
                elif alert['direction'] == 'below' and current_price <= alert['target_price']:
                    triggered.append(alert)
                    alert['active'] = False
            
            # Other alert types would be checked similarly
        
        return triggered
    
    def remove_alert(self, alert_id):
        """Remove alert by ID"""
        for alert in self.active_alerts:
            if alert['id'] == alert_id:
                alert['active'] = False
                return True
        return False
    
    def get_active_alerts(self):
        """Get all active alerts"""
        return [a for a in self.active_alerts if a['active']]


# ════════════════════════════════════════════════════════════════════════════
# DATA STORAGE MODULE
# ════════════════════════════════════════════════════════════════════════════

class DataStorage:
    """Data storage and caching"""
    
    def __init__(self, cache_dir='cache'):
        self.cache_dir = cache_dir
        os.makedirs(cache_dir, exist_ok=True)
    
    def save_to_cache(self, key, data, expiry_hours=24):
        """Save data to cache"""
        cache_file = os.path.join(self.cache_dir, f"{key}.json")
        
        cache_data = {
            'data': data,
            'timestamp': datetime.now().timestamp(),
            'expiry': datetime.now().timestamp() + expiry_hours * 3600
        }
        
        try:
            with open(cache_file, 'w') as f:
                json.dump(cache_data, f)
            return True
        except:
            return False
    
    def load_from_cache(self, key):
        """Load data from cache"""
        cache_file = os.path.join(self.cache_dir, f"{key}.json")
        
        if not os.path.exists(cache_file):
            return None
        
        try:
            with open(cache_file, 'r') as f:
                cache_data = json.load(f)
            
            if datetime.now().timestamp() > cache_data.get('expiry', 0):
                return None
            
            return cache_data.get('data')
        except:
            return None
    
    def clear_cache(self):
        """Clear all cache"""
        for filename in os.listdir(self.cache_dir):
            if filename.endswith('.json'):
                os.remove(os.path.join(self.cache_dir, filename))
    
    def save_signal_history(self, signals):
        """Save signal history"""
        history_file = os.path.join(self.cache_dir, 'signals.json')
        
        try:
            with open(history_file, 'w') as f:
                json.dump(signals, f, indent=2)
            return True
        except:
            return False
    
    def load_signal_history(self):
        """Load signal history"""
        history_file = os.path.join(self.cache_dir, 'signals.json')
        
        if not os.path.exists(history_file):
            return []
        
        try:
            with open(history_file, 'r') as f:
                return json.load(f)
        except:
            return []


# ════════════════════════════════════════════════════════════════════════════
# ADVANCED PATTERN RECOGNITION MODULE
# ════════════════════════════════════════════════════════════════════════════

class PatternRecognition:
    """Advanced chart pattern recognition"""
    
    @staticmethod
    def detect_head_and_shoulders(prices):
        """Detect Head and Shoulders pattern"""
        if len(prices) < 50:
            return {'pattern': 'none', 'valid': False}
        
        # Find swing highs
        highs = [prices[i] for i in range(5, len(prices) - 5) if prices[i] == max(prices[i-5:i+6])]
        
        if len(highs) < 3:
            return {'pattern': 'none', 'valid': False}
        
        # Check for H&S
        left_shoulder = highs[-3]
        head = highs[-2]
        right_shoulder = highs[-1]
        
        if head > left_shoulder and head > right_shoulder and abs(left_shoulder - right_shoulder) < head * 0.05:
            return {'pattern': 'head_and_shoulders', 'valid': True, 'head': head, 'neckline': min(left_shoulder, right_shoulder)}
        
        # Inverse H&S
        lows = [prices[i] for i in range(5, len(prices) - 5) if prices[i] == min(prices[i-5:i+6])]
        
        if len(lows) >= 3:
            left_shoulder = lows[-3]
            head = lows[-2]
            right_shoulder = lows[-1]
            
            if head < left_shoulder and head < right_shoulder and abs(left_shoulder - right_shoulder) < head * 0.05:
                return {'pattern': 'inverse_head_and_shoulders', 'valid': True, 'head': head, 'neckline': max(left_shoulder, right_shoulder)}
        
        return {'pattern': 'none', 'valid': False}
    
    @staticmethod
    def detect_triangle_pattern(prices, window=20):
        """Detect triangle patterns"""
        if len(prices) < window:
            return {'pattern': 'none'}
        
        # Find recent swing points
        highs = []
        lows = []
        
        for i in range(5, len(prices) - 5):
            if prices[i] == max(prices[i-5:i+6]):
                highs.append(prices[i])
            if prices[i] == min(prices[i-5:i+6]):
                lows.append(prices[i])
        
        if len(highs) < 2 or len(lows) < 2:
            return {'pattern': 'none'}
        
        # Check for ascending triangle
        if highs[-1] > highs[-2] and lows[-1] > lows[-2]:
            return {'pattern': 'ascending_triangle', 'direction': 'bullish'}
        
        # Check for descending triangle
        if highs[-1] < highs[-2] and lows[-1] < lows[-2]:
            return {'pattern': 'descending_triangle', 'direction': 'bearish'}
        
        # Check for symmetrical triangle
        if abs(highs[-1] - highs[-2]) < abs(highs[-1]) * 0.02 and abs(lows[-1] - lows[-2]) < abs(lows[-1]) * 0.02:
            return {'pattern': 'symmetrical_triangle', 'direction': 'neutral'}
        
        return {'pattern': 'none'}
    
    @staticmethod
    def detect_double_top_bottom(prices, threshold=0.02):
        """Detect Double Top/Bottom"""
        if len(prices) < 30:
            return {'pattern': 'none'}
        
        # Find swing highs
        highs = [prices[i] for i in range(5, len(prices) - 5) if prices[i] == max(prices[i-5:i+6])]
        
        if len(highs) >= 2:
            if abs(highs[-1] - highs[-2]) / highs[-2] < threshold:
                return {'pattern': 'double_top', 'valid': True, 'level': highs[-1]}
        
        # Find swing lows
        lows = [prices[i] for i in range(5, len(prices) - 5) if prices[i] == min(prices[i-5:i+6])]
        
        if len(lows) >= 2:
            if abs(lows[-1] - lows[-2]) / lows[-2] < threshold:
                return {'pattern': 'double_bottom', 'valid': True, 'level': lows[-1]}
        
        return {'pattern': 'none'}
    
    @staticmethod
    def detect_wedge_pattern(prices, window=20):
        """Detect rising/falling wedge"""
        if len(prices) < window:
            return {'pattern': 'none'}
        
        # Get recent highs and lows
        recent = prices[-window:]
        highs = [recent[i] for i in range(3, len(recent) - 3) if recent[i] == max(recent[i-3:i+4])]
        lows = [recent[i] for i in range(3, len(recent) - 3) if recent[i] == min(recent[i-3:i+4])]
        
        if len(highs) >= 2 and len(lows) >= 2:
            high_slope = (highs[-1] - highs[0]) / len(highs)
            low_slope = (lows[-1] - lows[0]) / len(lows)
            
            if high_slope > 0 and low_slope > 0 and high_slope < low_slope:
                return {'pattern': 'rising_wedge', 'direction': 'bearish'}
            elif high_slope < 0 and low_slope < 0 and high_slope > low_slope:
                return {'pattern': 'falling_wedge', 'direction': 'bullish'}
        
        return {'pattern': 'none'}
    
    @staticmethod
    def detect_pennant_pattern(prices, lookback=20):
        """Detect pennant pattern"""
        if len(prices) < lookback:
            return {'pattern': 'none'}
        
        # Find pole (strong move)
        pole_start = prices[-lookback]
        pole_end = prices[-lookback + 10]
        
        if abs(pole_end - pole_start) / pole_start > 0.05:
            # Flag/consolidation after pole
            consolidation = prices[-lookback + 10:]
            
            if max(consolidation) - min(consolidation) < abs(pole_end - pole_start) * 0.3:
                return {'pattern': 'pennant', 'direction': 'bullish' if pole_end > pole_start else 'bearish'}
        
        return {'pattern': 'none'}
    
    @staticmethod
    def detect_gartley_pattern(prices):
        """Detect Gartley harmonic pattern"""
        if len(prices) < 50:
            return {'pattern': 'none'}
        
        # Simplified - would need precise swing point identification
        return {'pattern': 'gartley', 'valid': False}
    
    @staticmethod
    def detect_price_action_signals(prices, highs, lows):
        """Detect price action signals"""
        signals = []
        
        # Pin bar
        if len(prices) >= 3:
            body = abs(prices[-1] - prices[-2])
            wick_high = highs[-1] - max(prices[-1], prices[-2])
            wick_low = min(prices[-1], prices[-2]) - lows[-1]
            
            if wick_high > body * 2:
                signals.append('bearish_pin_bar')
            if wick_low > body * 2:
                signals.append('bullish_pin_bar')
        
        # Engulfing
        if len(prices) >= 3:
            current_bearish = prices[-1] < prices[-2]
            previous_bearish = prices[-2] < prices[-3]
            
            if current_bearish and not previous_bearish:
                signals.append('bullish_engulfing')
            elif not current_bearish and previous_bearish:
                signals.append('bearish_engulfing')
        
        return signals


# ════════════════════════════════════════════════════════════════════════════
# SECTOR ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class SectorAnalyzer:
    """Sector and industry analysis"""
    
    SECTORS = {
        'Technology': ['AAPL', 'MSFT', 'GOOGL', 'META', 'NVDA', 'AMD', 'INTC', 'CSCO', 'ORCL', 'CRM'],
        'Healthcare': ['JNJ', 'PFE', 'UNH', 'MRK', 'ABBV', 'LLY', 'TMO', 'ABT', 'DHR', 'BMY'],
        'Financial': ['JPM', 'BAC', 'WFC', 'GS', 'MS', 'C', 'BLK', 'SCHW', 'AXP', 'V'],
        'Consumer': ['WMT', 'PG', 'KO', 'PEP', 'COST', 'HD', 'MCD', 'NKE', 'SBUX', 'TGT'],
        'Energy': ['XOM', 'CVX', 'COP', 'SLB', 'EOG', 'MPC', 'VLO', 'PSX', 'OXY', 'HAL'],
        'Industrial': ['BA', 'CAT', 'GE', 'MMM', 'HON', 'UPS', 'FDX', 'LMT', 'RTX', 'DE'],
        'Materials': ['LIN', 'APD', 'ECL', 'SHW', 'NEM', 'FCX', 'NUE', 'DOW', 'PPG', 'ALB'],
        'Utilities': ['NEE', 'DUK', 'SO', 'D', 'AEP', 'SRE', 'XOM', 'ED', 'PEG', 'WEC'],
        'Real Estate': ['AMT', 'PLD', 'CCI', 'EQIX', 'PSA', 'SPG', 'O', 'WELL', 'DLR', 'VICI'],
        'Communication': ['T', 'VZ', 'CMCSA', 'DIS', 'NFLX', 'TMUS', 'CHTR', 'EA', 'ATVI', 'TTWO']
    }
    
    @staticmethod
    def calculate_sector_momentum(sector_symbols, prices_dict):
        """Calculate sector momentum"""
        momentum = {}
        
        for sector, symbols in SectorAnalyzer.SECTORS.items():
            sector_prices = []
            for sym in symbols:
                if sym in prices_dict and len(prices_dict[sym]) > 20:
                    sector_prices.append(prices_dict[sym][-1] / prices_dict[sym][-20])
            
            if sector_prices:
                momentum[sector] = (sum(sector_prices) / len(sector_prices) - 1) * 100
        
        return momentum
    
    @staticmethod
    def identify_leading_sector(momentum_dict):
        """Identify leading sector"""
        if not momentum_dict:
            return None, 0
        
        leading = max(momentum_dict.items(), key=lambda x: x[1])
        return leading[0], leading[1]
    
    @staticmethod
    def identify_lagging_sector(momentum_dict):
        """Identify lagging sector"""
        if not momentum_dict:
            return None, 0
        
        lagging = min(momentum_dict.items(), key=lambda x: x[1])
        return lagging[0], lagging[1]
    
    @staticmethod
    def sector_correlation(sector_momentum):
        """Calculate sector correlation"""
        if len(sector_momentum) < 2:
            return {}
        
        sectors = list(sector_momentum.keys())
        correlations = {}
        
        for i in range(len(sectors)):
            for j in range(i + 1, len(sectors)):
                # Simple correlation
                corr = 1 if sector_momentum[sectors[i]] * sector_momentum[sectors[j]] > 0 else -1
                correlations[f"{sectors[i]}_{sectors[j]}"] = corr
        
        return correlations
    
    @staticmethod
    def rotation_strategy(sector_momentum, lookback=20):
        """Sector rotation strategy"""
        sorted_sectors = sorted(sector_momentum.items(), key=lambda x: x[1], reverse=True)
        
        return {
            'buy': sorted_sectors[:3],
            'sell': sorted_sectors[-3:],
            'neutral': sorted_sectors[3:-3]
        }


# ════════════════════════════════════════════════════════════════════════════
# CORRELATION ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class CorrelationMatrix:
    """Correlation matrix calculation and analysis"""
    
    @staticmethod
    def calculate_correlation_matrix(price_data):
        """Calculate full correlation matrix"""
        symbols = list(price_data.keys())
        matrix = {}
        
        for s1 in symbols:
            matrix[s1] = {}
            for s2 in symbols:
                if s1 == s2:
                    matrix[s1][s2] = 1.0
                else:
                    corr = CorrelationAnalyzer.calculate_correlation(
                        price_data[s1],
                        price_data[s2]
                    )
                    matrix[s1][s2] = round(corr, 3)
        
        return matrix
    
    @staticmethod
    def find_hedge_pairs(correlation_matrix, threshold=0.7):
        """Find pairs suitable for hedging"""
        pairs = []
        
        for s1 in correlation_matrix:
            for s2 in correlation_matrix[s1]:
                if s1 < s2:
                    corr = correlation_matrix[s1][s2]
                    
                    if abs(corr) > threshold:
                        pairs.append({
                            'pair': (s1, s2),
                            'correlation': corr,
                            'strategy': 'hedge' if corr < 0 else 'pair_trade'
                        })
        
        return pairs
    
    @staticmethod
    def diversify_score(correlation_matrix):
        """Calculate portfolio diversification score"""
        if not correlation_matrix:
            return 0
        
        symbols = list(correlation_matrix.keys())
        n = len(symbols)
        
        if n < 2:
            return 0
        
        # Average off-diagonal correlation
        total = 0
        count = 0
        
        for s1 in symbols:
            for s2 in symbols:
                if s1 != s2:
                    total += correlation_matrix[s1][s2]
                    count += 1
        
        avg_corr = total / count if count > 0 else 0
        
        # Diversification score (lower avg correlation = higher diversification)
        return max(0, 100 - avg_corr * 100)


# ════════════════════════════════════════════════════════════════════════════
# VOLATILITY ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class VolatilityAnalyzer:
    """Volatility analysis and forecasting"""
    
    @staticmethod
    def calculate_historical_volatility(prices, window=20):
        """Calculate historical volatility"""
        if len(prices) < window:
            return 0
        
        returns = [prices[i] / prices[i-1] - 1 for i in range(1, len(prices))]
        
        variance = sum((r - sum(returns)/len(returns)) ** 2 for r in returns) / len(returns)
        volatility = variance ** 0.5
        
        # Annualize
        annual_vol = volatility * (252 ** 0.5)
        
        return annual_vol * 100
    
    @staticmethod
    def calculate_implied_volatility_from_options(option_prices, strike, time_to_expiry, risk_free=0.02):
        """Calculate IV from options prices (simplified)"""
        # Would implement Black-Scholes to back out IV
        return 20  # Placeholder
    
    @staticmethod
    def volatility_regime_detection(prices, lookback=50):
        """Detect volatility regime"""
        if len(prices) < lookback:
            return 'unknown'
        
        volatility = VolatilityAnalyzer.calculate_historical_volatility(prices, lookback)
        
        if volatility < 15:
            return 'low'
        elif volatility < 30:
            return 'normal'
        elif volatility < 50:
            return 'high'
        else:
            return 'extreme'
    
    @staticmethod
    def volatility_skew(prices, options_data):
        """Calculate volatility skew"""
        # Would compare OTM puts vs calls
        return 0
    
    @staticmethod
    def term_structure(volatility_history):
        """Analyze volatility term structure"""
        if len(volatility_history) < 3:
            return 'flat'
        
        if volatility_history[-1] > volatility_history[0]:
            return 'upward'
        elif volatility_history[-1] < volatility_history[0]:
            return 'downward'
        else:
            return 'flat'


# ════════════════════════════════════════════════════════════════════════════
# FUNDAMENTAL ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class FundamentalAnalyzer:
    """Fundamental analysis and valuation"""
    
    @staticmethod
    def calculate_pe_ratio(price, earnings):
        """Calculate P/E Ratio"""
        if earnings == 0:
            return 0
        return price / earnings
    
    @staticmethod
    def calculate_pb_ratio(price, book_value):
        """Calculate P/B Ratio"""
        if book_value == 0:
            return 0
        return price / book_value
    
    @staticmethod
    def calculate_ps_ratio(price, sales):
        """Calculate P/S Ratio"""
        if sales == 0:
            return 0
        return price / sales
    
    @staticmethod
    def calculate_pc_ratio(price, cash):
        """Calculate P/Cash Flow Ratio"""
        if cash == 0:
            return 0
        return price / cash
    
    @staticmethod
    def calculate_ev_ebitda(enterprise_value, ebitda):
        """Calculate EV/EBITDA"""
        if ebitda == 0:
            return 0
        return enterprise_value / ebitda
    
    @staticmethod
    def calculate_dividend_yield(annual_dividend, price):
        """Calculate Dividend Yield"""
        if price == 0:
            return 0
        return (annual_dividend / price) * 100
    
    @staticmethod
    def calculate_peg_ratio(pe_ratio, growth_rate):
        """Calculate PEG Ratio"""
        if growth_rate == 0:
            return 0
        return pe_ratio / growth_rate
    
    @staticmethod
    def calculate_earnings_yield(earnings, price):
        """Calculate Earnings Yield"""
        if price == 0:
            return 0
        return (earnings / price) * 100
    
    @staticmethod
    def calculate_fcf_yield(fcf, market_cap):
        """Calculate FCF Yield"""
        if market_cap == 0:
            return 0
        return (fcf / market_cap) * 100
    
    @staticmethod
    def calculate_net_debt_ebitda(debt, cash, ebitda):
        """Calculate Net Debt/EBITDA"""
        if ebitda == 0:
            return 0
        return (debt - cash) / ebitda
    
    @staticmethod
    def calculate_roe(net_income, equity):
        """Calculate Return on Equity"""
        if equity == 0:
            return 0
        return (net_income / equity) * 100
    
    @staticmethod
    def calculate_roa(net_income, assets):
        """Calculate Return on Assets"""
        if assets == 0:
            return 0
        return (net_income / assets) * 100
    
    @staticmethod
    def calculate_roic(nopat, invested_capital):
        """Calculate Return on Invested Capital"""
        if invested_capital == 0:
            return 0
        return (nopat / invested_capital) * 100
    
    @staticmethod
    def calculate_gross_margin(revenue, cogs):
        """Calculate Gross Margin"""
        if revenue == 0:
            return 0
        return ((revenue - cogs) / revenue) * 100
    
    @staticmethod
    def calculate_operating_margin(operating_income, revenue):
        """Calculate Operating Margin"""
        if revenue == 0:
            return 0
        return (operating_income / revenue) * 100
    
    @staticmethod
    def calculate_net_margin(net_income, revenue):
        """Calculate Net Profit Margin"""
        if revenue == 0:
            return 0
        return (net_income / revenue) * 100
    
    @staticmethod
    def calculate_current_ratio(current_assets, current_liabilities):
        """Calculate Current Ratio"""
        if current_liabilities == 0:
            return 0
        return current_assets / current_liabilities
    
    @staticmethod
    def calculate_quick_ratio(current_assets, inventory, current_liabilities):
        """Calculate Quick Ratio"""
        if current_liabilities == 0:
            return 0
        return (current_assets - inventory) / current_liabilities
    
    @staticmethod
    def calculate_debt_equity(total_debt, equity):
        """Calculate Debt/Equity Ratio"""
        if equity == 0:
            return 0
        return total_debt / equity
    
    @staticmethod
    def calculate_interest_coverage(ebit, interest_expense):
        """Calculate Interest Coverage Ratio"""
        if interest_expense == 0:
            return 0
        return ebit / interest_expense
    
    @staticmethod
    def calculate_asset_turnover(revenue, assets):
        """Calculate Asset Turnover"""
        if assets == 0:
            return 0
        return revenue / assets
    
    @staticmethod
    def calculate_inventory_turnover(cogs, inventory):
        """Calculate Inventory Turnover"""
        if inventory == 0:
            return 0
        return cogs / inventory
    
    @staticmethod
    def calculate_receivables_turnover(revenue, receivables):
        """Calculate Receivables Turnover"""
        if receivables == 0:
            return 0
        return revenue / receivables
    
    @staticmethod
    def estimate_fair_value(dcf_params):
        """Estimate fair value using DCF"""
        cash_flows = dcf_params.get('cash_flows', [])
        terminal_growth = dcf_params.get('terminal_growth', 0.03)
        discount_rate = dcf_params.get('discount_rate', 0.10)
        
        if not cash_flows:
            return 0
        
        # Terminal value
        terminal_value = cash_flows[-1] * (1 + terminal_growth) / (discount_rate - terminal_growth)
        
        # Discount cash flows
        pv = 0
        for i, cf in enumerate(cash_flows):
            pv += cf / ((1 + discount_rate) ** (i + 1))
        
        pv += terminal_value / ((1 + discount_rate) ** len(cash_flows))
        
        return pv
    
    @staticmethod
    def calculate_graham_number(eps, bvps):
        """Calculate Graham Number"""
        return (22.5 * eps * bvps) ** 0.5
    
    @staticmethod
    def calculate_shadow_price(book_value, growth, earnings, dividends):
        """Calculate Benjamin Graham's Shadow Price"""
        if book_value == 0 or earnings == 0:
            return 0
        
        # V = EPS * (8.5 + 2g) * 4.4 / AAA_yield
        v = earnings * (8.5 + 2 * growth) * 4.4 / 5  # Assuming 5% AAA yield
        return v
    
    @staticmethod
    def calculate_earnings_per_share(net_income, shares):
        """Calculate EPS"""
        if shares == 0:
            return 0
        return net_income / shares
    
    @staticmethod
    def calculate_book_value_per_share(equity, shares):
        """Calculate Book Value Per Share"""
        if shares == 0:
            return 0
        return equity / shares
    
    @staticmethod
    def calculate_dividend_payout_ratio(dividends, earnings):
        """Calculate Dividend Payout Ratio"""
        if earnings == 0:
            return 0
        return (dividends / earnings) * 100
    
    @staticmethod
    def calculate_retention_rate(net_income, dividends):
        """Calculate Retention Rate"""
        if net_income == 0:
            return 0
        return ((net_income - dividends) / net_income) * 100
    
    @staticmethod
    def calculate_sustainable_growth_rate(roe, retention_rate):
        """Calculate Sustainable Growth Rate"""
        return roe * retention_rate / 100


# ════════════════════════════════════════════════════════════════════════════
# ECONOMIC CALENDAR MODULE
# ════════════════════════════════════════════════════════════════════════════

class EconomicCalendar:
    """Economic calendar and event impact analysis"""
    
    HIGH_IMPACT_EVENTS = [
        'Non-Farm Payrolls', 'FOMC Meeting Minutes', 'GDP Growth Rate',
        'CPI', 'Interest Rate Decision', 'Unemployment Rate',
        'Retail Sales', 'Manufacturing PMI'
    ]
    
    MEDIUM_IMPACT_EVENTS = [
        'Housing Starts', 'Building Permits', 'Trade Balance',
        'Current Account', 'Industrial Production', 'Business Inventories'
    ]
    
    @staticmethod
    def get_upcoming_events():
        """Get upcoming economic events"""
        # Would integrate with economic data API
        return []
    
    @staticmethod
    def calculate_event_impact(event_type):
        """Calculate potential market impact"""
        if event_type in EconomicCalendar.HIGH_IMPACT_EVENTS:
            return {'impact': 'high', 'expected_move': 2.0}
        elif event_type in EconomicCalendar.MEDIUM_IMPACT_EVENTS:
            return {'impact': 'medium', 'expected_move': 1.0}
        else:
            return {'impact': 'low', 'expected_move': 0.5}
    
    @staticmethod
    def get_fomc_schedule():
        """Get FOMC meeting schedule"""
        return {
            '2024': ['Jan 30-31', 'Mar 19-20', 'Apr 30-May 1', 'Jun 11-12']
        }
    
    @staticmethod
    def get_earnings_season():
        """Get earnings season calendar"""
        return {
            'Q1': ['Jan', 'Feb', 'Mar'],
            'Q2': ['Apr', 'May', 'Jun'],
            'Q3': ['Jul', 'Aug', 'Sep'],
            'Q4': ['Oct', 'Nov', 'Dec']
        }


# ════════════════════════════════════════════════════════════════════════════
# CURRENCY AND FOREX MODULE
# ════════════════════════════════════════════════════════════════════════════

class ForexAnalyzer:
    """Forex and currency analysis"""
    
    @staticmethod
    def calculate_currency_strength(currency, price_data):
        """Calculate currency strength index"""
        if currency not in price_data or len(price_data[currency]) < 20:
            return 50
        
        returns = [price_data[currency][i] / price_data[currency][i-1] - 1 for i in range(1, len(price_data[currency]))]
        
        # Average return vs USD
        strength = 50 + sum(returns) / len(returns) * 1000
        
        return max(0, min(100, strength))
    
    @staticmethod
    def carry_trade_yield(base_rate, quote_rate, leverage=10):
        """Calculate carry trade yield"""
        rate_diff = base_rate - quote_rate
        return rate_diff * leverage
    
    @staticmethod
    def calculate_real_exchange_rate(nominal_rate, inflation_diff):
        """Calculate real exchange rate"""
        return nominal_rate - inflation_diff
    
    @staticmethod
    def forex_correlation_analysis(pairs):
        """Analyze forex pair correlations"""
        correlations = {}
        
        pairs_list = list(pairs.keys())
        for i in range(len(pairs_list)):
            for j in range(i + 1, len(pairs_list)):
                corr = CorrelationAnalyzer.calculate_correlation(
                    pairs[pairs_list[i]],
                    pairs[pairs_list[j]]
                )
                correlations[f"{pairs_list[i]}_{pairs_list[j]}"] = corr
        
        return correlations
    
    @staticmethod
    def currency_regime_detection(price_history):
        """Detect currency regime"""
        if len(price_history) < 20:
            return 'unknown'
        
        # Volatility-based regime
        returns = [price_history[i] / price_history[i-1] - 1 for i in range(1, len(price_history))]
        vol = (sum((r - sum(returns)/len(returns)) ** 2 for r in returns) / len(returns)) ** 0.5 * (252 ** 0.5) * 100
        
        if vol < 8:
            return 'low_volatility'
        elif vol < 15:
            return 'normal'
        elif vol < 25:
            return 'high_volatility'
        else:
            return 'crisis'


# ════════════════════════════════════════════════════════════════════════════
# COMMODITY ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class CommodityAnalyzer:
    """Commodity market analysis"""
    
    @staticmethod
    def calculate_commodity_index(commodity_prices):
        """Calculate commodity index"""
        if not commodity_prices:
            return 0
        
        returns = []
        for symbol, prices in commodity_prices.items():
            if len(prices) > 10:
                ret = (prices[-1] - prices[-10]) / prices[-10] * 100
                returns.append(ret)
        
        return sum(returns) / len(returns) if returns else 0
    
    @staticmethod
    def backwardation_contango(prices, futures_curve):
        """Determine backwardation or contango"""
        if not futures_curve or len(futures_curve) < 2:
            return 'unknown'
        
        if futures_curve[-1] < futures_curve[0]:
            return 'backwardation'
        elif futures_curve[-1] > futures_curve[0]:
            return 'contango'
        else:
            return 'flat'
    
    @staticmethod
    def gold_oil_ratio(gold_price, oil_price):
        """Calculate Gold/Oil Ratio"""
        if oil_price == 0:
            return 0
        return gold_price / oil_price
    
    @staticmethod
    def silver_gold_ratio(silver_price, gold_price):
        """Calculate Silver/Gold Ratio"""
        if gold_price == 0:
            return 0
        return silver_price / gold_price
    
    @staticmethod
    def copper_gold_ratio(copper_price, gold_price):
        """Calculate Copper/Gold Ratio (Copper/Oil proxy)"""
        if gold_price == 0:
            return 0
        return copper_price / gold_price
    
    @staticmethod
    def calculate_contango_profit(futures_curve, storage_cost):
        """Calculate potential contango profit"""
        if not futures_curve or len(futures_curve) < 2:
            return 0
        
        contango = (futures_curve[-1] - futures_curve[0]) / futures_curve[0] * 100
        return contango - storage_cost
    
    @staticmethod
    def seasonal_commodity_patterns(commodity_type):
        """Get seasonal patterns for commodities"""
        patterns = {
            'crude_oil': {'best_months': ['Nov', 'Dec'], 'worst_months': ['Jun', 'Jul']},
            'natural_gas': {'best_months': ['Dec', 'Jan'], 'worst_months': ['Apr', 'May']},
            'gold': {'best_months': ['Jan', 'Sep'], 'worst_months': ['Mar', 'Apr']},
            'silver': {'best_months': ['Jan', 'Dec'], 'worst_months': ['Mar', 'Apr']},
            'corn': {'best_months': ['Apr', 'Aug'], 'worst_months': ['Dec', 'Jan']},
            'wheat': {'best_months': ['Mar', 'Jun'], 'worst_months': ['Sep', 'Oct']}
        }
        
        return patterns.get(commodity_type, {})


# ════════════════════════════════════════════════════════════════════════════
# CRYPTO ON-CHAIN ANALYTICS MODULE
# ════════════════════════════════════════════════════════════════════════════

class CryptoOnChain:
    """On-chain metrics for cryptocurrencies"""
    
    @staticmethod
    def calculate_hodl_waves(prices, ages):
        """Calculate HODL waves (simplified)"""
        waves = {}
        
        # Group by age
        age_buckets = ['<1m', '1-3m', '3-6m', '6-12m', '1-3y', '3-5y', '>5y']
        
        # Simplified - would need UTXO data
        for bucket in age_buckets:
            waves[bucket] = random.uniform(10, 30)  # Placeholder
        
        return waves
    
    @staticmethod
    def reserve_risk(prices, reserves):
        """Calculate Reserve Risk metric"""
        if not reserves or len(reserves) < 30:
            return 0
        
        # HODLer capitulation indicator
        reserve_ratio = prices[-1] / (sum(reserves[-30:]) / 30) if sum(reserves[-30:]) > 0 else 0
        
        return reserve_ratio
    
    @staticmethod
    def metcalfe_law_value(active_addresses):
        """Value based on Metcalfe's Law"""
        if not active_addresses or len(active_addresses) < 30:
            return 0
        
        # Network value ~ active_addresses^2
        return len(active_addresses) ** 2
    
    @staticmethod
    def nvt_ratio(network_value, transaction_volume):
        """NVT Ratio (Network Value to Transactions)"""
        if transaction_volume == 0:
            return 0
        
        return network_value / transaction_volume
    
    @staticmethod
    def hash_ribbon_signal(hash_rate, difficulty):
        """Hash Ribbon signal for BTC"""
        if len(hash_rate) < 30 or len(difficulty) < 30:
            return 'neutral'
        
        # 30-day vs 60-day MA of hash rate
        ma_30 = sum(hash_rate[-30:]) / 30
        ma_60 = sum(hash_rate[-60:]) / 60 if len(hash_rate) >= 60 else ma_30
        
        if ma_30 > ma_60 and difficulty[-1] > difficulty[-30]:
            return 'bullish_halving'
        
        return 'neutral'
    
    @staticmethod
    def puell_multiple(issuance, moving_avg):
        """Puell Multiple for mining revenue"""
        if moving_avg == 0:
            return 1
        
        return issuance / moving_avg
    
    @staticmethod
    def stock_to_flow_ratio(total_supply, annual_production):
        """Stock to Flow model"""
        if annual_production == 0:
            return 0
        
        return total_supply / annual_production
    
    @staticmethod
    def rainbow_chart_index(price, rainbow_bands):
        """Rainbow Chart index"""
        if not rainbow_bands:
            return 'neutral'
        
        for i, band in enumerate(rainbow_bands):
            if price < band:
                return ['red', 'orange', 'yellow', 'green', 'blue', 'indigo', 'violet'][i]
        
        return 'rainbow_top'


# ════════════════════════════════════════════════════════════════════════════
# OPTIONS FLOW ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class OptionsFlow:
    """Options flow and unusual activity analysis"""
    
    @staticmethod
    def calculate_options_volume_ratio(call_volume, put_volume):
        """Calculate volume ratio"""
        if put_volume == 0:
            return 0
        
        return call_volume / put_volume
    
    @staticmethod
    def detect_unusual_activity(options_data):
        """Detect unusual options activity"""
        if not options_data:
            return {'unusual': False, 'activity_type': 'none'}
        
        # Compare to average volume
        avg_vol = sum(options_data.get('volumes', [])) / max(len(options_data.get('volumes', [])), 1)
        current_vol = options_data.get('current_volume', 0)
        
        if current_vol > avg_vol * 3:
            return {'unusual': True, 'activity_type': 'heavy_call' if options_data.get('call_ratio', 0.5) > 0.6 else 'heavy_put'}
        
        return {'unusual': False, 'activity_type': 'normal'}
    
    @staticmethod
    def put_call_sweep_signals(options_chain):
        """Detect put-call sweep signals"""
        signals = []
        
        # Look for large orders hitting ask (buying) or bid (selling)
        for option in options_chain:
            if option.get('size', 0) > 1000:
                if option.get('type') == 'call' and option.get('action') == 'buy':
                    signals.append({'type': 'call_sweep', 'strike': option.get('strike'), 'size': option.get('size')})
                elif option.get('type') == 'put' and option.get('action') == 'buy':
                    signals.append({'type': 'put_sweep', 'strike': option.get('strike'), 'size': option.get('size')})
        
        return signals
    
    @staticmethod
    def gamma_exposure_analysis(positions):
        """Calculate gamma exposure"""
        total_gamma = 0
        
        for pos in positions:
            gamma = pos.get('gamma', 0) * pos.get('size', 0)
            total_gamma += gamma
        
        return {'total_gamma': total_gamma, 'direction': 'long_gamma' if total_gamma > 0 else 'short_gamma'}
    
    @staticmethod
    def detect_smart_money_flow(options_trades):
        """Detect smart money flow from options"""
        if not options_trades:
            return {'direction': 'neutral', 'confidence': 0}
        
        # Large trades with good timing
        large_buys = sum(1 for t in options_trades if t.get('size', 0) > 500 and t.get('profit', 0) > 0)
        large_sells = sum(1 for t in options_trades if t.get('size', 0) > 500 and t.get('profit', 0) < 0)
        
        if large_buys > large_sells * 2:
            return {'direction': 'smart_money_buying', 'confidence': 0.8}
        elif large_sells > large_buys * 2:
            return {'direction': 'smart_money_selling', 'confidence': 0.8}
        
        return {'direction': 'neutral', 'confidence': 0.3}


# ════════════════════════════════════════════════════════════════════════════
# SENTIMENT AND SOCIAL METRICS MODULE
# ════════════════════════════════════════════════════════════════════════════

class SocialSentiment:
    """Social media and sentiment analysis"""
    
    @staticmethod
    def twitter_sentiment_analysis(symbol):
        """Analyze Twitter sentiment for symbol"""
        # Would integrate with Twitter API
        return {'sentiment': 'neutral', 'score': 0, 'volume': 0}
    
    @staticmethod
    def reddit_mention_analysis(subreddits):
        """Analyze Reddit mentions"""
        mentions = {}
        
        for sub in subreddits:
            # Would scrape Reddit
            mentions[sub] = {'mentions': 0, 'sentiment': 'neutral'}
        
        return mentions
    
    @staticmethod
    def google_trends_interest(symbol):
        """Get Google Trends interest"""
        # Would use Google Trends API
        return {'interest': 50, 'trend': 'stable'}
    
    @staticmethod
    def news_sentiment_analysis(news_articles):
        """Analyze news sentiment"""
        if not news_articles:
            return {'sentiment': 'neutral', 'score': 0}
        
        positive = sum(1 for a in news_articles if a.get('sentiment') == 'positive')
        negative = sum(1 for a in news_articles if a.get('sentiment') == 'negative')
        
        total = len(news_articles)
        
        if positive > negative:
            score = positive / total
            return {'sentiment': 'positive', 'score': score}
        elif negative > positive:
            score = -negative / total
            return {'sentiment': 'negative', 'score': score}
        
        return {'sentiment': 'neutral', 'score': 0}
    
    @staticmethod
    def fear_greed_index_advanced(sentiment_data):
        """Advanced Fear & Greed calculation"""
        # Weight different sources
        weights = {
            'market_momentum': 0.30,
            'volatility': 0.25,
            'put_call_ratio': 0.15,
            'junk_bond_demand': 0.10,
            'safe_haven_demand': 0.10,
            'market_depth': 0.10
        }
        
        score = 0
        for source, weight in weights.items():
            if source in sentiment_data:
                score += sentiment_data[source] * weight
        
        return {'index': score, 'sentiment': 'fear' if score < 35 else 'greed' if score > 65 else 'neutral'}


# ════════════════════════════════════════════════════════════════════════════
# EXECUTION AND ORDER MANAGEMENT MODULE
# ════════════════════════════════════════════════════════════════════════════

class OrderManager:
    """Order management and execution"""
    
    ORDER_TYPES = ['market', 'limit', 'stop', 'stop_limit', 'trailing_stop', 'bracket']
    
    def __init__(self, broker=None):
        self.broker = broker
        self.orders = []
        self.positions = {}
    
    def create_order(self, symbol, side, order_type, quantity, price=None, stop_price=None):
        """Create new order"""
        order = {
            'id': len(self.orders),
            'symbol': symbol,
            'side': side,  # 'buy' or 'sell'
            'type': order_type,
            'quantity': quantity,
            'price': price,
            'stop_price': stop_price,
            'status': 'pending',
            'created_at': datetime.now().isoformat()
        }
        
        self.orders.append(order)
        return order['id']
    
    def cancel_order(self, order_id):
        """Cancel order"""
        for order in self.orders:
            if order['id'] == order_id:
                order['status'] = 'cancelled'
                return True
        return False
    
    def modify_order(self, order_id, **kwargs):
        """Modify order"""
        for order in self.orders:
            if order['id'] == order_id:
                order.update(kwargs)
                return True
        return False
    
    def get_order_status(self, order_id):
        """Get order status"""
        for order in self.orders:
            if order['id'] == order_id:
                return order['status']
        return 'unknown'
    
    def get_open_orders(self):
        """Get all open orders"""
        return [o for o in self.orders if o['status'] in ['pending', 'partial']]
    
    def execute_order(self, order_id, execution_price):
        """Execute order at price"""
        for order in self.orders:
            if order['id'] == order_id:
                order['status'] = 'filled'
                order['filled_price'] = execution_price
                order['filled_quantity'] = order['quantity']
                
                # Update position
                symbol = order['symbol']
                if order['side'] == 'buy':
                    self.positions[symbol] = self.positions.get(symbol, 0) + order['quantity']
                else:
                    self.positions[symbol] = self.positions.get(symbol, 0) - order['quantity']
                
                return True
        return False
    
    def get_position(self, symbol):
        """Get current position"""
        return self.positions.get(symbol, 0)
    
    def close_position(self, symbol):
        """Close entire position"""
        position = self.positions.get(symbol, 0)
        if position != 0:
            return self.create_order(symbol, 'sell' if position > 0 else 'buy', 'market', abs(position))
        return None
    
    def get_all_positions(self):
        """Get all positions"""
        return {s: q for s, q in self.positions.items() if q != 0}


# ════════════════════════════════════════════════════════════════════════════
# RISK AND POSITION MANAGEMENT MODULE
# ════════════════════════════════════════════════════════════════════════════

class RiskManagerAdvanced:
    """Advanced risk and position management"""
    
    @staticmethod
    def calculate_kelly_position(entry_price, stop_loss, win_rate, win_loss_ratio):
        """Calculate Kelly Criterion position size"""
        if win_loss_ratio == 0 or win_rate == 0:
            return 0
        
        kelly = (win_rate / 100 * win_loss_ratio - (1 - win_rate / 100)) / win_loss_ratio
        
        # Apply fractional Kelly
        return max(0, min(kelly, 0.25))  # Max 25% of full Kelly
    
    @staticmethod
    def calculate_volatility_position(account_balance, risk_per_trade, volatility):
        """Position sizing based on volatility"""
        risk_amount = account_balance * risk_per_trade / 100
        
        # Risk = Position * Volatility
        position = risk_amount / volatility if volatility > 0 else 0
        
        return position
    
    @staticmethod
    def calculate_parabolic_position(account_balance, risk_per_trade, atr, current_price):
        """Parabolic SAR position sizing"""
        risk_amount = account_balance * risk_per_trade / 100
        position = risk_amount / (atr * 2)  # 2x ATR stop
        
        return position
    
    @staticmethod
    def calculate_margin_requirements(position, margin_rate):
        """Calculate margin requirements"""
        return position * margin_rate
    
    @staticmethod
    def check_margin_call(account_equity, margin_required):
        """Check if margin call triggered"""
        if margin_required == 0:
            return False
        
        return account_equity < margin_required * 1.25
    
    @staticmethod
    def calculate_max_risk_exposure(portfolio_value, max_risk_per_position, correlation_matrix):
        """Calculate maximum risk exposure given correlations"""
        base_risk = portfolio_value * max_risk_per_position / 100
        
        # Adjust for diversification benefit
        avg_corr = 0.5  # Simplified
        adjusted_risk = base_risk * (1 + avg_corr * 0.5)
        
        return adjusted_risk
    
    @staticmethod
    def calculate_tail_risk(var_95):
        """Calculate expected tail loss"""
        return var_95 * 2  # Approximate CVaR
    
    @staticmethod
    def stress_test_portfolio(positions, scenario):
        """Stress test portfolio under scenario"""
        loss = 0
        
        for symbol, position in positions.items():
            # Apply scenario losses
            symbol_loss = position * scenario.get(symbol, 0) / 100
            loss += symbol_loss
        
        return loss


# ════════════════════════════════════════════════════════════════════════════
# PERFORMANCE TRACKING MODULE
# ════════════════════════════════════════════════════════════════════════════

class PerformanceTracker:
    """Track and analyze trading performance"""
    
    def __init__(self):
        self.trades = []
        self.equity_curve = []
    
    def add_trade(self, trade):
        """Add trade to history"""
        self.trades.append(trade)
    
    def calculate_total_return(self):
        """Calculate total return"""
        if not self.trades:
            return 0
        
        initial = self.trades[0].get('initial_capital', 100000)
        final = sum(t.get('pnl', 0) for t in self.trades) + initial
        
        return (final - initial) / initial * 100
    
    def calculate_trade_statistics(self):
        """Calculate detailed trade statistics"""
        if not self.trades:
            return {}
        
        winning_trades = [t for t in self.trades if t.get('pnl', 0) > 0]
        losing_trades = [t for t in self.trades if t.get('pnl', 0) <= 0]
        
        avg_win = sum(t.get('pnl', 0) for t in winning_trades) / len(winning_trades) if winning_trades else 0
        avg_loss = sum(t.get('pnl', 0) for t in losing_trades) / len(losing_trades) if losing_trades else 0
        
        return {
            'total_trades': len(self.trades),
            'winning_trades': len(winning_trades),
            'losing_trades': len(losing_trades),
            'win_rate': len(winning_trades) / len(self.trades) * 100 if self.trades else 0,
            'avg_win': avg_win,
            'avg_loss': avg_loss,
            'avg_risk_reward': abs(avg_win / avg_loss) if avg_loss != 0 else 0,
            'largest_win': max(t.get('pnl', 0) for t in winning_trades) if winning_trades else 0,
            'largest_loss': min(t.get('pnl', 0) for t in losing_trades) if losing_trades else 0
        }
    
    def calculate_drawdown_series(self):
        """Calculate drawdown series"""
        if not self.equity_curve:
            return []
        
        peak = self.equity_curve[0]
        drawdowns = []
        
        for equity in self.equity_curve:
            if equity > peak:
                peak = equity
            dd = (peak - equity) / peak * 100 if peak > 0 else 0
            drawdowns.append(dd)
        
        return drawdowns
    
    def calculate_monthly_returns(self):
        """Calculate monthly returns"""
        monthly_returns = {}
        
        for trade in self.trades:
            month = trade.get('date', '')[:7]  # YYYY-MM
            if month not in monthly_returns:
                monthly_returns[month] = 0
            monthly_returns[month] += trade.get('pnl', 0)
        
        return monthly_returns
    
    def generate_performance_report(self):
        """Generate comprehensive performance report"""
        stats = self.calculate_trade_statistics()
        
        return {
            'total_return': self.calculate_total_return(),
            'statistics': stats,
            'drawdown_series': self.calculate_drawdown_series(),
            'monthly_returns': self.calculate_monthly_returns()
        }


# ════════════════════════════════════════════════════════════════════════════
# UTILITY FUNCTIONS
# ════════════════════════════════════════════════════════════════════════════

class Utilities:
    """Utility functions for the trading system"""
    
    @staticmethod
    def format_number(number, decimals=2):
        """Format number with commas"""
        return f"{number:,.{decimals}f}"
    
    @staticmethod
    def format_percentage(number):
        """Format as percentage"""
        return f"{number:+.2f}%"
    
    @staticmethod
    def format_currency(amount, currency='USD'):
        """Format as currency"""
        symbols = {'USD': '$', 'EUR': '€', 'GBP': '£', 'JPY': '¥'}
        return f"{symbols.get(currency, '$')}{amount:,.2f}"
    
    @staticmethod
    def calculate_timeframe_multiplier(from_tf, to_tf):
        """Calculate timeframe multiplier"""
        multipliers = {
            '1m': 1, '5m': 5, '15m': 15, '30m': 30,
            '1h': 60, '4h': 240, '1d': 1440, '1w': 10080
        }
        
        from_mult = multipliers.get(from_tf, 1)
        to_mult = multipliers.get(to_tf, 1)
        
        return to_mult / from_mult
    
    @staticmethod
    def is_market_open(exchange='NYSE'):
        """Check if market is open"""
        now = datetime.now()
        
        if exchange == 'NYSE':
            # NYSE hours: 9:30 AM - 4:00 PM ET
            if now.weekday() < 5:  # Mon-Fri
                hour = now.hour
                if 9 <= hour < 16:
                    return True
        elif exchange == 'CRYPTO':
            # Crypto is always open
            return True
        
        return False
    
    @staticmethod
    def calculate_business_days(start_date, end_date):
        """Calculate business days between dates"""
        days = 0
        current = start_date
        
        while current <= end_date:
            if current.weekday() < 5:
                days += 1
            current += timedelta(days=1)
        
        return days
    
    @staticmethod
    def get_next_earnings_date(symbol):
        """Get next earnings date"""
        # Would integrate with earnings calendar API
        return None
    
    @staticmethod
    def detect_timezone_from_symbol(symbol):
        """Detect timezone from symbol"""
        timezone_map = {
            'US': 'America/New_York',
            'UK': 'Europe/London',
            'EU': 'Europe/Berlin',
            'JP': 'Asia/Tokyo',
            'CN': 'Asia/Shanghai',
            'IN': 'Asia/Kolkata',
            'AU': 'Australia/Sydney'
        }
        
        return timezone_map.get(symbol[:2], 'UTC')


# ════════════════════════════════════════════════════════════════════════════
# CONFIGURATION AND SETTINGS
# ════════════════════════════════════════════════════════════════════════════

class Configuration:
    """System configuration and settings"""
    
    # Risk Settings
    MAX_PORTFOLIO_RISK = 2.0
    MAX_POSITION_RISK = 1.0
    MAX_LEVERAGE = 1.0
    
    # Trading Hours
    MARKET_OPEN_HOUR = 9
    MARKET_CLOSE_HOUR = 16
    
    # Signal Generation
    MIN_SIGNAL_CONFIDENCE = 0.40
    MIN_RR_RATIO = 1.5
    MAX_DRAWDOWN_THRESHOLD = 15.0
    
    # Data Settings
    CACHE_DURATION_HOURS = 1
    MAX_DATA_AGE_DAYS = 30
    API_TIMEOUT_SECONDS = 10
    
    # Alert Settings
    ALERT_COOLDOWN_MINUTES = 60
    MAX_ALERTS_PER_DAY = 20
    
    @classmethod
    def load_from_file(cls, filepath):
        """Load configuration from file"""
        try:
            with open(filepath, 'r') as f:
                config = json.load(f)
                for key, value in config.items():
                    if hasattr(cls, key):
                        setattr(cls, key, value)
            return True
        except:
            return False
    
    @classmethod
    def save_to_file(cls, filepath):
        """Save configuration to file"""
        config = {k: v for k, v in cls.__dict__.items() if not k.startswith('_') and not callable(v)}
        
        try:
            with open(filepath, 'w') as f:
                json.dump(config, f, indent=2)
            return True
        except:
            return False


# ════════════════════════════════════════════════════════════════════════════
# ADVANCED SCREENING AND FILTERS MODULE
# ════════════════════════════════════════════════════════════════════════════

class AdvancedScreeners:
    """Advanced screening and filtering capabilities"""
    
    @staticmethod
    def screen_for_breakout(prices, volumes, threshold=3):
        """Screen for price breakouts with volume confirmation"""
        breakouts = []
        
        for symbol, data in prices.items():
            if len(data) < 20 or symbol not in volumes:
                continue
            
            # Calculate price change
            change = (data[-1] - data[-10]) / data[-10] * 100
            
            # Calculate volume surge
            avg_vol = sum(volumes[symbol][-20:]) / 20
            vol_surge = volumes[symbol][-1] / avg_vol if avg_vol > 0 else 1
            
            if change > threshold and vol_surge > 2:
                breakouts.append({
                    'symbol': symbol,
                    'change': change,
                    'volume_surge': vol_surge,
                    'score': change * vol_surge
                })
        
        return sorted(breakouts, key=lambda x: x['score'], reverse=True)
    
    @staticmethod
    def screen_for_divergence(prices, indicator_data):
        """Screen for bullish/bearish divergences"""
        divergences = []
        
        for symbol in prices:
            if symbol not in indicator_data or len(prices[symbol]) < 30:
                continue
            
            # Check for bullish divergence
            price_low = min(prices[symbol][-10:])
            indicator_low = min(indicator_data[symbol][-10:])
            
            # Compare to previous period
            if prices[symbol][-1] > prices[symbol][-10] and indicator_data[symbol][-1] < indicator_data[symbol][-10]:
                divergences.append({
                    'symbol': symbol,
                    'type': 'bullish_divergence',
                    'strength': 'strong'
                })
            
            # Check for bearish divergence
            price_high = max(prices[symbol][-10:])
            indicator_high = max(indicator_data[symbol][-10:])
            
            if prices[symbol][-1] < prices[symbol][-10] and indicator_data[symbol][-1] > indicator_data[symbol][-10]:
                divergences.append({
                    'symbol': symbol,
                    'type': 'bearish_divergence',
                    'strength': 'strong'
                })
        
        return divergences
    
    @staticmethod
    def screen_for_liquidity_sweeps(prices, highs, lows):
        """Screen for liquidity sweeps and stop hunts"""
        sweeps = []
        
        for symbol in prices:
            if len(prices[symbol]) < 20:
                continue
            
            recent_highs = highs.get(symbol, [])[-20:]
            recent_lows = lows.get(symbol, [])[-20:]
            
            # Find liquidity zones
            if recent_highs and max(recent_highs[-5:]) > max(recent_highs[:-5]) * 1.02:
                sweeps.append({
                    'symbol': symbol,
                    'type': 'buy_side_liquidity',
                    'level': max(recent_highs)
                })
            
            if recent_lows and min(recent_lows[-5:]) < min(recent_lows[:-5]) * 0.98:
                sweeps.append({
                    'symbol': symbol,
                    'type': 'sell_side_liquidity',
                    'level': min(recent_lows)
                })
        
        return sweeps
    
    @staticmethod
    def screen_for_accumulation_distribution(prices, volumes):
        """Screen for accumulation/distribution patterns"""
        patterns = []
        
        for symbol in prices:
            if len(prices[symbol]) < 20 or symbol not in volumes:
                continue
            
            # Calculate A/D line
            ad_line = TechnicalIndicators.obv(prices[symbol], volumes[symbol])
            
            # Price trend
            price_trend = prices[symbol][-1] - prices[symbol][-20]
            
            # Compare A/D with price
            if ad_line > 0 and price_trend < 0:
                patterns.append({
                    'symbol': symbol,
                    'pattern': 'bullish_divergence_adr',
                    'signal': 'accumulation'
                })
            elif ad_line < 0 and price_trend > 0:
                patterns.append({
                    'symbol': symbol,
                    'pattern': 'bearish_divergence_adr',
                    'signal': 'distribution'
                })
        
        return patterns
    
    @staticmethod
    def screen_for_volume_profile_breaks(prices, volumes, vp_data):
        """Screen for volume profile breaks"""
        breaks = []
        
        for symbol in prices:
            if symbol not in vp_data or len(prices[symbol]) < 20:
                continue
            
            poc = vp_data[symbol].get('poc', 0)
            
            # Check if price broke POC
            if prices[symbol][-1] > poc * 1.02:
                breaks.append({
                    'symbol': symbol,
                    'direction': 'bullish',
                    'poc': poc,
                    'strength': (prices[symbol][-1] - poc) / poc * 100
                })
            elif prices[symbol][-1] < poc * 0.98:
                breaks.append({
                    'symbol': symbol,
                    'direction': 'bearish',
                    'poc': poc,
                    'strength': (poc - prices[symbol][-1]) / poc * 100
                })
        
        return breaks
    
    @staticmethod
    def screen_for_ichimoku_signals(prices, highs, lows):
        """Screen for Ichimoku Cloud signals"""
        signals = []
        
        for symbol in prices:
            if len(prices[symbol]) < 50:
                continue
            
            ichimoku_data = TechnicalIndicators.ichimoku(highs.get(symbol, prices[symbol]), 
                                                          lows.get(symbol, prices[symbol]), 
                                                          prices[symbol])
            
            current_price = prices[symbol][-1]
            
            # Tenkan-Kijun cross
            if ichimoku_data['tenkan'] > ichimoku_data['kijun']:
                signals.append({
                    'symbol': symbol,
                    'signal': 'tenkan_kijun_bullish_cross',
                    'strength': 0.6
                })
            else:
                signals.append({
                    'symbol': symbol,
                    'signal': 'tenkan_kijun_bearish_cross',
                    'strength': 0.6
                })
            
            # Cloud break
            if ichimoku_data['cloud'] == 'green' and current_price > max(ichimoku_data['senkou_a'], ichimoku_data['senkou_b']):
                signals.append({
                    'symbol': symbol,
                    'signal': 'bullish_cloud_break',
                    'strength': 0.8
                })
            elif ichimoku_data['cloud'] == 'red' and current_price < min(ichimoku_data['senkou_a'], ichimoku_data['senkou_b']):
                signals.append({
                    'symbol': symbol,
                    'signal': 'bearish_cloud_break',
                    'strength': 0.8
                })
        
        return signals


# ════════════════════════════════════════════════════════════════════════════
# WATCHLIST MANAGEMENT MODULE
# ════════════════════════════════════════════════════════════════════════════

class WatchlistManager:
    """Manage multiple watchlists"""
    
    def __init__(self):
        self.watchlists = {
            'momentum': [],
            'value': [],
            'growth': [],
            'dividend': [],
            'earnings': [],
            'custom': []
        }
    
    def add_to_watchlist(self, watchlist_name, symbol):
        """Add symbol to watchlist"""
        if watchlist_name not in self.watchlists:
            self.watchlists[watchlist_name] = []
        
        if symbol not in self.watchlists[watchlist_name]:
            self.watchlists[watchlist_name].append(symbol)
            return True
        return False
    
    def remove_from_watchlist(self, watchlist_name, symbol):
        """Remove symbol from watchlist"""
        if watchlist_name in self.watchlists and symbol in self.watchlists[watchlist_name]:
            self.watchlists[watchlist_name].remove(symbol)
            return True
        return False
    
    def get_watchlist(self, watchlist_name):
        """Get all symbols in watchlist"""
        return self.watchlists.get(watchlist_name, [])
    
    def get_all_watchlists(self):
        """Get all watchlists"""
        return self.watchlists
    
    def move_between_watchlists(self, from_list, to_list, symbol):
        """Move symbol between watchlists"""
        if self.remove_from_watchlist(from_list, symbol):
            return self.add_to_watchlist(to_list, symbol)
        return False
    
    def get_watchlist_signals(self, signals_dict):
        """Get signals for all watchlist symbols"""
        watchlist_signals = {}
        
        for watchlist_name, symbols in self.watchlists.items():
            watchlist_signals[watchlist_name] = []
            
            for symbol in symbols:
                if symbol in signals_dict:
                    watchlist_signals[watchlist_name].append(signals_dict[symbol])
        
        return watchlist_signals
    
    def save_watchlists(self, filepath):
        """Save watchlists to file"""
        try:
            with open(filepath, 'w') as f:
                json.dump(self.watchlists, f)
            return True
        except:
            return False
    
    def load_watchlists(self, filepath):
        """Load watchlists from file"""
        try:
            with open(filepath, 'r') as f:
                self.watchlists = json.load(f)
            return True
        except:
            return False


# ════════════════════════════════════════════════════════════════════════════
# AUTOMATION AND SCHEDULING MODULE
# ════════════════════════════════════════════════════════════════════════════

class Scheduler:
    """Task scheduling and automation"""
    
    def __init__(self):
        self.tasks = []
        self.running = False
    
    def add_task(self, task_name, schedule_type, params):
        """Add scheduled task"""
        task = {
            'id': len(self.tasks),
            'name': task_name,
            'schedule_type': schedule_type,  # 'hourly', 'daily', 'weekly'
            'params': params,
            'enabled': True,
            'last_run': None,
            'next_run': None
        }
        
        self.tasks.append(task)
        return task['id']
    
    def remove_task(self, task_id):
        """Remove task"""
        self.tasks = [t for t in self.tasks if t['id'] != task_id]
    
    def enable_task(self, task_id):
        """Enable task"""
        for task in self.tasks:
            if task['id'] == task_id:
                task['enabled'] = True
                return True
        return False
    
    def disable_task(self, task_id):
        """Disable task"""
        for task in self.tasks:
            if task['id'] == task_id:
                task['enabled'] = False
                return True
        return False
    
    def get_due_tasks(self):
        """Get tasks that are due to run"""
        now = datetime.now()
        due_tasks = []
        
        for task in self.tasks:
            if not task['enabled']:
                continue
            
            if task['next_run'] and task['next_run'] <= now:
                due_tasks.append(task)
        
        return due_tasks
    
    def run_task(self, task_id):
        """Execute a specific task"""
        for task in self.tasks:
            if task['id'] == task_id:
                # Execute task
                task['last_run'] = datetime.now().isoformat()
                
                # Calculate next run
                if task['schedule_type'] == 'hourly':
                    task['next_run'] = datetime.now() + timedelta(hours=1)
                elif task['schedule_type'] == 'daily':
                    task['next_run'] = datetime.now() + timedelta(days=1)
                elif task['schedule_type'] == 'weekly':
                    task['next_run'] = datetime.now() + timedelta(weeks=1)
                
                return True
        return False
    
    def run_all_due_tasks(self):
        """Run all due tasks"""
        due_tasks = self.get_due_tasks()
        
        for task in due_tasks:
            self.run_task(task['id'])
        
        return len(due_tasks)


# ════════════════════════════════════════════════════════════════════════════
# REPORTING AND EXPORT MODULE
# ════════════════════════════════════════════════════════════════════════════

class ReportingEngine:
    """Generate trading reports and exports"""
    
    @staticmethod
    def generate_daily_report(signals, positions, performance):
        """Generate daily trading report"""
        report = {
            'date': datetime.now().isoformat(),
            'signals_generated': len(signals),
            'positions': positions,
            'performance': performance,
            'summary': {
                'total_pnl': performance.get('total_pnl', 0),
                'win_rate': performance.get('win_rate', 0),
                'trades_count': performance.get('trades_count', 0)
            }
        }
        
        return report
    
    @staticmethod
    def generate_weekly_report(daily_reports):
        """Generate weekly summary report"""
        total_pnl = sum(r['summary']['total_pnl'] for r in daily_reports)
        total_trades = sum(r['summary']['trades_count'] for r in daily_reports)
        
        winning_days = sum(1 for r in daily_reports if r['summary']['total_pnl'] > 0)
        
        return {
            'week_start': daily_reports[0]['date'] if daily_reports else None,
            'week_end': daily_reports[-1]['date'] if daily_reports else None,
            'total_pnl': total_pnl,
            'total_trades': total_trades,
            'winning_days': winning_days,
            'losing_days': len(daily_reports) - winning_days,
            'avg_daily_pnl': total_pnl / len(daily_reports) if daily_reports else 0
        }
    
    @staticmethod
    def export_to_csv(data, filename):
        """Export data to CSV"""
        import csv
        
        try:
            with open(filename, 'w', newline='') as f:
                if data:
                    writer = csv.DictWriter(f, fieldnames=data[0].keys())
                    writer.writeheader()
                    writer.writerows(data)
            return True
        except:
            return False
    
    @staticmethod
    def export_to_json(data, filename):
        """Export data to JSON"""
        try:
            with open(filename, 'w') as f:
                json.dump(data, f, indent=2)
            return True
        except:
            return False
    
    @staticmethod
    def generate_signal_summary_pdf(signals):
        """Generate PDF summary of signals"""
        # Would integrate with PDF library
        return {'status': 'generated', 'file': 'signals_summary.pdf'}
    
    @staticmethod
    def generate_performance_charts(performance_data):
        """Generate performance charts"""
        charts = {
            'equity_curve': [],
            'drawdown_chart': [],
            'monthly_returns': [],
            'trade_distribution': []
        }
        
        # Generate chart data
        return charts


# ════════════════════════════════════════════════════════════════════════════
# BACKTESTING ADVANCED MODULE
# ════════════════════════════════════════════════════════════════════════════

class AdvancedBacktester:
    """Advanced backtesting capabilities"""
    
    def __init__(self, initial_capital=100000):
        self.initial_capital = initial_capital
        self.trades = []
        self.equity_curve = [initial_capital]
    
    def add_strategy_signal(self, signal_type, price, quantity):
        """Add strategy signal to backtest"""
        if signal_type == 'buy':
            self.trades.append({
                'type': 'buy',
                'price': price,
                'quantity': quantity,
                'time': len(self.equity_curve)
            })
        elif signal_type == 'sell' and self.trades:
            # Match with most recent buy
            buy_trade = self.trades[-1]
            pnl = (price - buy_trade['price']) * quantity
            self.trades.append({
                'type': 'sell',
                'price': price,
                'quantity': quantity,
                'pnl': pnl,
                'time': len(self.equity_curve)
            })
    
    def run_monte_carlo_simulation(self, num_simulations=1000):
        """Run Monte Carlo simulation on backtest results"""
        if not self.trades:
            return {}
        
        # Get trade returns
        returns = [t.get('pnl', 0) for t in self.trades if 'pnl' in t]
        
        if not returns:
            return {}
        
        # Run simulations
        final_values = []
        for _ in range(num_simulations):
            capital = self.initial_capital
            
            for ret in returns:
                # Random sample with replacement
                sampled_ret = random.choice(returns)
                capital += sampled_ret
            
            final_values.append(capital)
        
        final_values.sort()
        
        return {
            'mean': sum(final_values) / len(final_values),
            'median': final_values[len(final_values) // 2],
            'worst_case': final_values[int(len(final_values) * 0.05)],
            'best_case': final_values[int(len(final_values) * 0.95)],
            'std_dev': (sum((v - sum(final_values)/len(final_values)) ** 2 for v in final_values) / len(final_values)) ** 0.5
        }
    
    def walk_forward_optimization(self, prices, lookback=100, forward=20):
        """Walk-forward optimization"""
        results = []
        
        for i in range(lookback, len(prices) - forward):
            train_data = prices[i-lookback:i]
            test_data = prices[i:i+forward]
            
            # Optimize parameters on training data
            best_params = {}  # Would optimize actual params
            
            # Test on forward period
            test_result = {}  # Would run backtest on test data
            
            results.append({
                'train_period': (i-lookback, i),
                'test_period': (i, i+forward),
                'params': best_params,
                'result': test_result
            })
        
        return results
    
    def calculate_sharpe_from_trades(self):
        """Calculate Sharpe ratio from trade PnL"""
        if not self.trades:
            return 0
        
        pnl_list = [t.get('pnl', 0) for t in self.trades if 'pnl' in t]
        
        if not pnl_list:
            return 0
        
        returns = [pnl / self.initial_capital for pnl in pnl_list]
        
        avg_return = sum(returns) / len(returns)
        std_dev = (sum((r - sum(returns)/len(returns)) ** 2 for r in returns) / len(returns)) ** 0.5
        
        return avg_return / std_dev if std_dev > 0 else 0
    
    def calculate_max_consecutive_losses(self):
        """Calculate maximum consecutive losing trades"""
        if not self.trades:
            return 0
        
        max_losses = 0
        current_losses = 0
        
        for trade in self.trades:
            if 'pnl' in trade and trade['pnl'] < 0:
                current_losses += 1
                max_losses = max(max_losses, current_losses)
            else:
                current_losses = 0
        
        return max_losses
    
    def calculate_expectancy(self):
        """Calculate trade expectancy"""
        if not self.trades:
            return 0
        
        wins = [t.get('pnl', 0) for t in self.trades if 'pnl' in t and t['pnl'] > 0]
        losses = [abs(t.get('pnl', 0)) for t in self.trades if 'pnl' in t and t['pnl'] < 0]
        
        if not wins or not losses:
            return 0
        
        win_rate = len(wins) / len(self.trades)
        avg_win = sum(wins) / len(wins)
        avg_loss = sum(losses) / len(losses)
        
        return (win_rate * avg_win) - ((1 - win_rate) * avg_loss)


# ════════════════════════════════════════════════════════════════════════════
# MULTI-TIMEFRAME ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class MultiTimeframeAnalyzer:
    """Multi-timeframe analysis for trading decisions"""
    
    @staticmethod
    def analyze_alignment(prices_dict):
        """Analyze alignment across timeframes"""
        if not prices_dict:
            return {'alignment': 'neutral', 'strength': 0}
        
        timeframes = list(prices_dict.keys())
        
        if len(timeframes) < 2:
            return {'alignment': 'unknown', 'strength': 0}
        
        # Get trend direction for each timeframe
        trends = []
        for tf in timeframes:
            prices = prices_dict[tf]
            if len(prices) > 10:
                trend = 'up' if prices[-1] > prices[-10] else 'down'
                trends.append(trend)
        
        # Check alignment
        if all(t == 'up' for t in trends):
            return {'alignment': 'bullish', 'strength': len(timeframes)}
        elif all(t == 'down' for t in trends):
            return {'alignment': 'bearish', 'strength': len(timeframes)}
        else:
            return {'alignment': 'mixed', 'strength': 0}
    
    @staticmethod
    def find_confluence_zones(prices_dict):
        """Find price levels with confluence across timeframes"""
        if not prices_dict:
            return []
        
        levels = []
        
        # Get key levels from each timeframe
        for tf, prices in prices_dict.items():
            if len(prices) > 20:
                # Support/resistance levels
                high = max(prices[-20:])
                low = min(prices[-20:])
                levels.append({'level': high, 'type': 'resistance', 'source': tf})
                levels.append({'level': low, 'type': 'support', 'source': tf})
        
        # Find overlapping levels
        confluent = []
        for level in levels:
            matches = [l for l in levels if abs(l['level'] - level['level']) / level['level'] < 0.02]
            
            if len(matches) >= 2:
                confluent.append({
                    'level': level['level'],
                    'type': level['type'],
                    'sources': [m['source'] for m in matches],
                    'strength': len(matches)
                })
        
        return confluent
    
    @staticmethod
    def determine_entry_on_tf_alignment(alignment, current_price, target_levels):
        """Determine entry based on multi-TF alignment"""
        if alignment['alignment'] == 'bullish':
            return {
                'action': 'buy',
                'confidence': alignment['strength'] / 5,
                'entry': target_levels.get('support', current_price)
            }
        elif alignment['alignment'] == 'bearish':
            return {
                'action': 'sell',
                'confidence': alignment['strength'] / 5,
                'entry': target_levels.get('resistance', current_price)
            }
        
        return {'action': 'wait', 'confidence': 0, 'entry': None}


# ════════════════════════════════════════════════════════════════════════════
# CORRELATION WITH MARKETS MODULE
# ════════════════════════════════════════════════════════════════════════════

class MarketCorrelation:
    """Analyze correlation with broader markets"""
    
    @staticmethod
    def calculate_beta(asset_returns, market_returns):
        """Calculate market beta"""
        if len(asset_returns) != len(market_returns) or len(asset_returns) < 2:
            return 1.0
        
        mean_asset = sum(asset_returns) / len(asset_returns)
        mean_market = sum(market_returns) / len(market_returns)
        
        covariance = sum((a - mean_asset) * (m - mean_market) for a, m in zip(asset_returns, market_returns))
        variance = sum((m - mean_market) ** 2 for m in market_returns)
        
        return covariance / variance if variance != 0 else 1.0
    
    @staticmethod
    def calculate_correlation_with_sectors(asset_returns, sector_returns):
        """Calculate correlation with sectors"""
        correlations = {}
        
        for sector, returns in sector_returns.items():
            corr = CorrelationAnalyzer.calculate_correlation(asset_returns, returns)
            correlations[sector] = corr
        
        return correlations
    
    @staticmethod
    def calculate_relative_strength_vs_market(asset_prices, market_prices):
        """Calculate relative strength vs market"""
        if len(asset_prices) < 2 or len(market_prices) < 2:
            return 1.0
        
        asset_return = (asset_prices[-1] - asset_prices[0]) / asset_prices[0]
        market_return = (market_prices[-1] - market_prices[0]) / market_prices[0]
        
        return asset_return - market_return
    
    @staticmethod
    def detect_regime_correlation(prices_dict, regime):
        """Analyze correlation in different market regimes"""
        regime_data = {k: v for k, v in prices_dict.items() if regime in v.get('regimes', [])}
        
        return regime_data


# ════════════════════════════════════════════════════════════════════════════
# DRAWDOWN PROTECTION MODULE
# ════════════════════════════════════════════════════════════════════════════

class DrawdownProtection:
    """Drawdown protection and recovery strategies"""
    
    @staticmethod
    def check_drawdown_threshold(current_drawdown, threshold=15):
        """Check if drawdown exceeds threshold"""
        return current_drawdown >= threshold
    
    @staticmethod
    def calculate_reduction_factor(drawdown):
        """Calculate position size reduction factor"""
        if drawdown < 5:
            return 1.0
        elif drawdown < 10:
            return 0.75
        elif drawdown < 15:
            return 0.5
        elif drawdown < 20:
            return 0.25
        else:
            return 0.0
    
    @staticmethod
    def trigger_stoploss_reset(signals, drawdown):
        """Trigger stop-loss reset after large drawdown"""
        if drawdown > 10:
            # Reset to breakeven stops
            return {'action': 'reset_stops', 'reason': 'drawdown_protection', 'new_stop': 'breakeven'}
        return None
    
    @staticmethod
    def calculate_recovery_target(current_equity, peak_equity):
        """Calculate recovery target"""
        if peak_equity == 0:
            return 0
        
        recovery_needed = (peak_equity - current_equity) / peak_equity * 100
        return recovery_needed
    
    @staticmethod
    def aggressive_recovery_plan(drawdown):
        """Create aggressive recovery plan after drawdown"""
        if drawdown < 5:
            return {'plan': 'normal', 'risk_level': 'normal'}
        elif drawdown < 10:
            return {'plan': 'cautious', 'risk_level': 'reduced', 'max_risk': 1.0}
        elif drawdown < 20:
            return {'plan': 'recovery', 'risk_level': 'minimal', 'max_risk': 0.5, 'focus': 'low_volatility'}
        else:
            return {'plan': 'preserve', 'risk_level': 'extreme', 'max_risk': 0.25, 'actions': ['close_all', 'wait']}


# ════════════════════════════════════════════════════════════════════════════
# NEWS IMPACT ANALYSIS MODULE
# ════════════════════════════════════════════════════════════════════════════

class NewsImpactAnalyzer:
    """Analyze impact of news on price movement"""
    
    @staticmethod
    def calculate_news_sentiment_impact(sentiment_score, price_change):
        """Calculate impact of news sentiment on price"""
        if abs(price_change) < 1:
            return 'neutral'
        
        if sentiment_score > 0.5 and price_change > 2:
            return 'confirmed_positive'
        elif sentiment_score < -0.5 and price_change < -2:
            return 'confirmed_negative'
        elif sentiment_score > 0.5 and price_change < -2:
            return 'divergence_negative'
        elif sentiment_score < -0.5 and price_change > 2:
            return 'divergence_positive'
        
        return 'neutral'
    
    @staticmethod
    def find_earnings_reaction(earnings_date, price_before, price_after):
        """Calculate earnings reaction"""
        change = (price_after - price_before) / price_before * 100
        
        if abs(change) < 2:
            return {'reaction': 'no_move', 'change': change}
        elif change > 10:
            return {'reaction': 'beat_expectations', 'change': change}
        elif change < -10:
            return {'reaction': 'miss_expectations', 'change': change}
        else:
            return {'reaction': 'in_line', 'change': change}
    
    @staticmethod
    def analyze_guidance_impact(guidance_type, guidance_value, price_change):
        """Analyze guidance impact"""
        if guidance_type == 'raise':
            if price_change > 5:
                return 'positive_beat'
            elif price_change > 0:
                return 'positive_muted'
            else:
                return 'guidance_price_divergence'
        
        return 'neutral'


# ════════════════════════════════════════════════════════════════════════════
# CALENDAR EFFECTS MODULE
# ════════════════════════════════════════════════════════════════════════════

class CalendarEffects:
    """Analyze calendar effects on returns"""
    
    @staticmethod
    def get_day_of_week_effect(returns, day_of_week):
        """Calculate day of week effect"""
        day_returns = [r for r, d in returns if d == day_of_week]
        
        if not day_returns:
            return 0
        
        return sum(day_returns) / len(day_returns)
    
    @staticmethod
    def get_month_effect(returns, month):
        """Calculate month effect"""
        month_returns = [r for r, m in returns if m == month]
        
        if not month_returns:
            return 0
        
        return sum(month_returns) / len(month_returns)
    
    @staticmethod
    def get_holiday_effect(prices, holiday_dates):
        """Analyze holiday effect"""
        effects = []
        
        for holiday in holiday_dates:
            # Find prices around holiday
            pre_holiday = [p for p in prices if p['date'] < holiday and p['date'] > holiday - timedelta(days=5)]
            post_holiday = [p for p in prices if p['date'] > holiday and p['date'] < holiday + timedelta(days=5)]
            
            if pre_holiday and post_holiday:
                effect = (post_holiday[0]['price'] - pre_holiday[-1]['price']) / pre_holiday[-1]['price'] * 100
                effects.append({'holiday': holiday, 'effect': effect})
        
        return effects
    
    @staticmethod
    def get_quarter_end_effect(prices):
        """Analyze quarter-end effect"""
        quarter_ends = [3, 6, 9, 12]
        
        return {'effect': 'window_dressing', 'months': quarter_ends}


# ════════════════════════════════════════════════════════════════════════════
# MAIN ENTRY POINT
# ════════════════════════════════════════════════════════════════════════════

if __name__ == "__main__":
    signals = main()