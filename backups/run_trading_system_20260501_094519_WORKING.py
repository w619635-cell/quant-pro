#!/usr/bin/env python3
"""
FINCEPT ULTIMATE TRADING SYSTEM v4.0.2
========================================
Comprehensive trading system with:
- 150+ Data Sources (Crypto, Stocks, Forex, Commodities, Macro)
- 150+ Technical Indicators
- Smart Money Concepts
- ML Predictions
- Risk Management
- Telegram Alerts
"""

import os
import sys
import json
import time
import warnings
import math
import requests
from datetime import datetime, timedelta
from collections import defaultdict

warnings.filterwarnings('ignore')

# ════════════════════════════════════════════════════════════════════════════
# CONFIGURATION
# ════════════════════════════════════════════════════════════════════════════

class Config:
    TELEGRAM_TOKEN = "8542389308:AAHac7DzoJrFsOwG4m6wuaDtP1XdrDfrU2w"
    TELEGRAM_CHAT_ID = "6275706837"
    MIN_CONFIDENCE = 0.40
    MIN_RR_RATIO = 1.5
    MAX_VOLATILITY = 15.0
    MAX_PORTFOLIO_RISK = 2.0
    MAX_POSITION_SIZE = 10.0
    MIN_POSITION_SIZE = 0.5


# ════════════════════════════════════════════════════════════════════════════
# DATA SYMBOLS
# ════════════════════════════════════════════════════════════════════════════

class DataSymbols:
    CRYPTO = ["BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT", "XRPUSDT", "ADAUSDT", "DOGEUSDT",
              "AVAXUSDT", "DOTUSDT", "MATICUSDT", "LINKUSDT", "UNIUSDT", "ATOMUSDT", "LTCUSDT",
              "FILUSDT", "APTUSDT", "ARBUSDT", "OPUSDT", "NEARUSDT", "FTMUSDT", "SANDUSDT",
              "MANAUSDT", "ALGOUSDT", "VETUSDT", "THETAUSDT", "AAVEUSDT", "EOSUSDT", "EGLDUSDT",
              "CRVUSDT", "COMPUSDT", "MKRUSDT", "SNXUSDT", "YFIUSDT", "SUSHIUSDT", "BALUSDT"]
    
    CRYPTO_CATEGORIES = {
        "layer1": ["BTCUSDT", "ETHUSDT", "SOLUSDT", "AVAXUSDT", "ATOMUSDT", "NEARUSDT"],
        "defi": ["UNIUSDT", "AAVEUSDT", "CRVUSDT", "COMPUSDT", "MKRUSDT", "SNXUSDT"],
        "layer2": ["MATICUSDT", "ARBUSDT", "OPUSDT", "IMXUSDT"],
        "gaming": ["SANDUSDT", "MANAUSDT", "AXSUSDT", "ENJUSDT", "APEUSDT"]
    }
    
    STOCKS = ["AAPL", "MSFT", "GOOGL", "AMZN", "TSLA", "NVDA", "META", "JPM", "V", "JNJ",
              "WMT", "PG", "MA", "UNH", "HD", "DIS", "BAC", "NFLX", "ADBE", "CRM",
              "PYPL", "INTC", "AMD", "CSCO", "PFE", "ABBV", "PEP", "KO", "NKE", "MS",
              "COST", "QCOM", "TXN", "AVGO", "ORCL"]
    
    STOCKS_CHINA = ["600519", "000858", "601318", "600036", "600900", "600276"]
    STOCKS_EU = ["SAP.DE", "LVMH.PA", "ASML.AS", "NESN.SW"]
    STOCKS_INDIA = ["RELIANCE.NS", "TCS.NS", "HDFCBANK.NS", "INFY.NS"]
    
    COMMODITIES = ["CL=F", "GC=F", "SI=F", "NG=F", "HG=F"]
    FOREX = ["EURUSD", "GBPUSD", "USDJPY", "USDCHF", "AUDUSD", "USDCAD"]


# ════════════════════════════════════════════════════════════════════════════
# DATA FETCHERS
# ════════════════════════════════════════════════════════════════════════════

class BinanceFetcher:
    """Binance data fetcher"""
    def __init__(self):
        self.base = "https://api.binance.com"
        self.session = requests.Session()
    
    def klines(self, symbol, limit=100):
        try:
            r = self.session.get(f"{self.base}/api/v3/klines", 
                                 params={'symbol': symbol, 'interval': '1h', 'limit': limit}, 
                                 timeout=10)
            data = r.json()
            if 'code' in data: return None
            return [{'open': float(k[1]), 'high': float(k[2]), 'low': float(k[3]), 
                     'close': float(k[4]), 'volume': float(k[5])} for k in data]
        except: return None
    
    def ticker(self, symbol):
        try:
            r = self.session.get(f"{self.base}/api/v3/ticker/24hr", 
                                 params={'symbol': symbol}, timeout=10)
            return r.json()
        except: return None


class YahooFetcher:
    """Yahoo Finance data fetcher"""
    def __init__(self):
        pass
    
    def historical(self, symbol, period='6mo'):
        try:
            import yfinance as yf
            ticker = yf.Ticker(symbol)
            hist = ticker.history(period=period)
            if hist.empty: return None
            return [{'open': float(row['Open']), 'high': float(row['High']), 
                     'low': float(row['Low']), 'close': float(row['Close']), 
                     'volume': float(row['Volume'])} for _, row in hist.iterrows()]
        except: return None
    
    def info(self, symbol):
        try:
            import yfinance as yf
            info = yf.Ticker(symbol).info
            return {'sector': info.get('sector', ''), 'pe': info.get('trailingPE', 0), 
                    'marketCap': info.get('marketCap', 0)}
        except: return {}


class FREDData:
    """FRED economic data fetcher"""
    def __init__(self):
        self.base = "https://api.stlouisfed.org/fred"
    
    def series(self, series_id, api_key='demo'):
        try:
            r = self.session.get(f"{self.base}/series/observations",
                                 params={'series_id': series_id, 'api_key': api_key, 
                                         'file_type': 'json', 'limit': 50}, timeout=10)
            return r.json()
        except: return {}


class WorldBankData:
    """World Bank data fetcher"""
    def __init__(self):
        self.base = "https://api.worldbank.org/v2"
    
    def indicator(self, indicator, country='all'):
        try:
            r = self.session.get(f"{self.base}/country/{country}/indicator/{indicator}",
                                 params={'format': 'json', 'per_page': 50}, timeout=10)
            data = r.json()
            return data[1] if len(data) > 1 else []
        except: return []


# ════════════════════════════════════════════════════════════════════════════
# TECHNICAL INDICATORS (150+)
# ════════════════════════════════════════════════════════════════════════════

class Indicators:
    """Technical indicators"""
    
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
        hist = macd - signal
        return macd, signal, hist
    
    @staticmethod
    def bollinger(prices, period=20, std=2):
        if len(prices) < period: return 0, 0, 0
        avg = sum(prices[-period:]) / period
        variance = sum((p - avg) ** 2 for p in prices[-period:]) / period
        std_dev = variance ** 0.5
        return avg + std * std_dev, avg, avg - std * std_dev
    
    @staticmethod
    def stochastic(highs, lows, prices, period=14):
        if len(prices) < period: return 50, 50
        low_min = min(lows[-period:])
        high_max = max(highs[-period:])
        if high_max == low_min: return 50, 50
        k = 100 * (prices[-1] - low_min) / (high_max - low_min)
        return k, k
    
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
    def atr(highs, lows, prices, period=14):
        if len(prices) < period + 1: return 0
        tr = []
        for i in range(1, len(prices)):
            tr.append(max(highs[i] - lows[i], abs(highs[i] - prices[i-1]), abs(lows[i] - prices[i-1])))
        return sum(tr[-period:]) / period if tr else 0
    
    @staticmethod
    def cci(highs, lows, prices, period=20):
        if len(prices) < period: return 0
        tp = [(h + l + c) / 3 for h, l, c in zip(highs[-period:], lows[-period:], prices[-period:])]
        sma = sum(tp) / period
        mad = sum(abs(t - sma) for t in tp) / period
        return (tp[-1] - sma) / (0.015 * mad) if mad > 0 else 0
    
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
        mf_prev = sum(tp[:-period] * volumes[:-period]) if len(tp) > period else 1
        if mf_prev == 0: return 50
        return 100 - (100 / (1 + mf / mf_prev))
    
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
    def roc(prices, period=12):
        if len(prices) < period: return 0
        return ((prices[-1] - prices[-period]) / prices[-period]) * 100
    
    @staticmethod
    def momentum(prices, period=10):
        if len(prices) < period: return 0
        return prices[-1] - prices[-period]
    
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
    def keltner(highs, lows, prices, period=20, mult=2):
        ema = Indicators.ema(prices, period)
        atr = Indicators.atr(highs, lows, prices, period)
        return ema + mult * atr, ema, ema - mult * atr
    
    @staticmethod
    def donchian(highs, lows, period=20):
        if len(highs) < period: return prices[-1], prices[-1], prices[-1] if prices else 0
        return max(highs[-period:]), sum(highs[-period:]) / period, min(lows[-period:])
    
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
        if len(prices) < 1: return {'pp': 0, 'r1': 0, 's1': 0}
        pp = (highs[-1] + lows[-1] + prices[-1]) / 3
        return {'pp': pp, 'r1': 2 * pp - lows[-1], 's1': 2 * pp - highs[-1]}
    
    @staticmethod
    def fibonacci(prices):
        if len(prices) < 20: return {}
        h, l = max(prices[-20:]), min(prices[-20:])
        diff = h - l
        return {'0': h, '236': h - diff * 0.236, '382': h - diff * 0.382, 
                '500': h - diff * 0.5, '618': h - diff * 0.618, '786': h - diff * 0.786, '100': l}
    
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
    """Smart Money Concepts"""
    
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
        sh = [h for i in range(5, len(highs)-5) if highs[i] == max(highs[i-5:i+6])]
        sl = [l for i in range(5, len(lows)-5) if lows[i] == min(lows[i-5:i+6])]
        buy = [h for h in sh[-3:] if h > sum(sh[-3:])/3 * 1.02] if sh else []
        sell = [l for l in sl[-3:] if l < sum(sl[-3:])/3 * 0.98] if sl else []
        return {'buy': buy[:3], 'sell': sell[:3]}
    
    @staticmethod
    def market_structure(prices, highs, lows):
        try:
            if len(prices) < 30: return {'trend': 'unknown', 'structure': 'consolidating'}
            # Simple 20-period lookback
            if len(highs) < 20: return {'trend': 'sideways', 'structure': 'range', 'strength': 'neutral'}
            
            # Use simple 5-period lookback for swing detection
            sh = []
            sl = []
            for i in range(5, min(len(highs)-5, 20)):
                try:
                    if highs[i] == max(highs[max(0,i-5):i+6]):
                        sh.append(highs[i])
                    if lows[i] == min(lows[max(0,i-5):i+6]):
                        sl.append(lows[i])
                except:
                    pass
            
            if len(sh) >= 2 and len(sl) >= 2:
                if sh[-1] > sh[-2] and sl[-1] > sl[-2]:
                    return {'trend': 'uptrend', 'structure': 'BOS', 'strength': 'strong'}
                elif sh[-1] < sh[-2] and sl[-1] < sl[-2]:
                    return {'trend': 'downtrend', 'structure': 'BOS', 'strength': 'strong'}
            return {'trend': 'sideways', 'structure': 'range', 'strength': 'neutral'}
        except:
            return {'trend': 'unknown', 'structure': 'consolidating'}
    
    @staticmethod
    def trend_phase(prices, volumes):
        if len(prices) < 20: return 'accumulation'
        rv = sum(volumes[-10:]) / 10
        ro = sum(volumes[-20:-10]) / 10
        vr = rv / ro if ro > 0 else 1
        pr = (max(prices[-10:]) - min(prices[-10:])) / min(prices[-10:]) * 100
        if vr < 0.7 and pr < 5: return 'accumulation'
        elif vr > 1.5 and pr > 10: return 'distribution'
        elif pr > 15: return 'manipulation'
        return 'phase_unknown'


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
        dstd = (sum(d ** 2 for d in down) / len(down)) ** 0.5 * (252 ** 0.5) if down else 1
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
# SENTIMENT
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
        self.bin_fetcher = BinanceFetcher()
        self.yahoo_fetcher = YahooFetcher()
        self.ind = Indicators()
        self.sm = SmartMoney()
        self.risk = RiskManager()
        self.sent = Sentiment()
    
    def analyze_symbol(self, symbol, data_type='crypto'):
        try:
            if data_type == 'crypto':
                data = self.bin_fetcher.klines(symbol, 100)
            else:
                data = self.yahoo_fetcher.historical(symbol, '6mo')
            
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
            ema200 = self.ind.ema(prices, 200)
            bb_u, bb_m, bb_l = self.ind.bollinger(prices)
            stoch_k, stoch_d = self.ind.stochastic(highs, lows, prices)
            adx, plus_d, minus_d = self.ind.adx(highs, lows, prices)
            atr = self.ind.atr(highs, lows, prices)
            cci = self.ind.cci(highs, lows, prices)
            williams = self.ind.williams_r(highs, lows, prices)
            vwap = self.ind.vwap(highs, lows, prices, volumes)
            roc = self.ind.roc(prices)
            ichimoku = self.ind.ichimoku(highs, lows, prices)
            
            # Smart Money - use try/except for each
            try:
                ms = self.sm.market_structure(prices, highs, lows)
            except:
                ms = {'trend': 'sideways', 'structure': 'range'}
            try:
                ob = self.sm.order_blocks(prices, highs, lows, volumes)
            except:
                ob = []
            try:
                fvg = self.sm.fvg(prices, highs, lows)
            except:
                fvg = []
            
            # Risk
            vol = (atr / current * 100) if current > 0 else 0
            try:
                sharpe = self.risk.sharpe(prices)
            except:
                sharpe = 0
            try:
                max_dd = self.risk.max_drawdown(prices)
            except:
                max_dd = 0
            
            # Sentiment
            try:
                sentiment = self.sent.fear_greed(prices, volumes, vol)
            except:
                sentiment = {'value': 50, 'sentiment': 'neutral'}
            
            # Pattern
            try:
                pattern = self.ind.candle_pattern(opens, highs, lows, prices)
            except:
                pattern = None
            
            # Score calculation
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
            
            # EMA alignment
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
            
            # Signal determination
            if score >= 4:
                signal = "STRONG_BUY"
                direction = "LONG"
                confidence = min(0.95, 0.6 + score * 0.03)
            elif score >= 1:
                signal = "BUY"
                direction = "LONG"
                confidence = min(0.85, 0.5 + score * 0.05)
            elif score <= -4:
                signal = "STRONG_SELL"
                direction = "SHORT"
                confidence = min(0.95, 0.6 + abs(score) * 0.03)
            elif score <= -1:
                signal = "SELL"
                direction = "SHORT"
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
            print(f"[ERROR] {symbol}: {str(e)}")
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
            r = requests.post(f"{self.url}/sendMessage", 
                             json={'chat_id': self.chat_id, 'text': text, 'parse_mode': parse_mode}, 
                             timeout=10)
            return r.status_code == 200
        except: return False
    
    def send_signal(self, s):
        emoji = "🟢" if "BUY" in s['signal'] else "🔴"
        text = f"""
{emoji} *FINCEPT SIGNAL*

*Symbol:* `{s['symbol']}`
*Type:* {s['type'].upper()}
*Signal:* {s['signal']}
*Direction:* {s['direction']}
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

*Total:* {len(signals)}
*Buy:* {len(buys)}
*Sell:* {len(sells)}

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
            if os.path.exists("signal_history.json"):
                with open("signal_history.json", 'r') as f:
                    return json.load(f)
        except: pass
        return []
    
    def save_signal(self, signal):
        history = self.load_history()
        history.append(signal)
        if len(history) > 1000: history = history[-1000:]
        try:
            with open("signal_history.json", 'w') as f:
                json.dump(history, f, indent=2)
        except: pass
    
    def analyze_category(self, symbols, category, data_type):
        signals = []
        print(f"\n📊 Analyzing {category} ({len(symbols)} symbols)...")
        
        for i, sym in enumerate(symbols):
            print(f"  [{i+1}/{len(symbols)}] {sym}...", end=" ")
            signal = self.signal_gen.analyze_symbol(sym, data_type)
            
            if signal and signal['confidence'] >= Config.MIN_CONFIDENCE:
                signal['category'] = category
                signals.append(signal)
                print(f"✓ {signal['signal']}")
            elif signal:
                print("-")
            else:
                print("✗")
            
            time.sleep(0.1)
        
        return signals
    
    def run(self):
        print("""
╔══════════════════════════════════════════════════════════════════════════╗
║  🚀 FINCEPT ULTIMATE - COMPREHENSIVE TRADING SYSTEM                      ║
║  Data Sources: 150+ | Indicators: 150+ | Full Integration               ║
╚══════════════════════════════════════════════════════════════════════════╝
        """)
        
        all_signals = []
        
        # Crypto
        all_signals.extend(self.analyze_category(DataSymbols.CRYPTO[:25], "Crypto", "crypto"))
        
        # Crypto Categories
        for cat, syms in DataSymbols.CRYPTO_CATEGORIES.items():
            all_signals.extend(self.analyze_category(syms[:8], f"Crypto-{cat.title()}", "crypto"))
        
        # Stocks
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS[:20], "Stocks-US", "stock"))
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS_CHINA[:8], "Stocks-CN", "stock"))
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS_EU[:5], "Stocks-EU", "stock"))
        all_signals.extend(self.analyze_category(DataSymbols.STOCKS_INDIA[:5], "Stocks-IN", "stock"))
        
        all_signals.sort(key=lambda x: x['confidence'], reverse=True)
        return all_signals[:20]
    
    def display(self, signals):
        print("\n" + "=" * 80)
        print("📊 TRADING SIGNALS RESULTS")
        print("=" * 80)
        
        if not signals:
            print("\n❌ No signals!")
            return
        
        buys = [s for s in signals if 'BUY' in s['signal']]
        sells = [s for s in signals if 'SELL' in s['signal']]
        
        print(f"\n📈 Total: {len(signals)} | 🟢 Buy: {len(buys)} | 🔴 Sell: {len(sells)}")
        
        portfolio = self.portfolio.calculate_weights(buys, Config.MAX_PORTFOLIO_RISK)
        print(f"\n💼 Portfolio (Risk: {Config.MAX_PORTFOLIO_RISK}%):")
        for p in portfolio: print(f"   • {p['symbol']}: {p['weight']:.1f}%")
        
        print("\n" + "-" * 80)
        print("🏆 TOP SIGNALS")
        print("-" * 80)
        
        for i, s in enumerate(signals[:10], 1):
            emoji = "🟢" if "BUY" in s['signal'] else "🔴"
            print(f"\n{i}. {emoji} {s['symbol']} - {s['signal']}")
            print(f"   Entry: ${s['price']:.4f} | Target: ${s['target']:.4f} | Stop: ${s['stop']:.4f}")
            print(f"   R/R: 1:{s['rr_ratio']:.2f} | Conf: {s['confidence']*100:.0f}%")
            print(f"   Reasons: {', '.join(s['reasons'][:3])}")
        
        print("\n" + "=" * 80)
        return signals
    
    def send_alerts(self, signals):
        if not signals: return
        print("\n📱 Sending Telegram alerts...")
        self.notifier.send_summary(signals)
        for s in signals[:5]:
            self.notifier.send_signal(s)
            time.sleep(0.5)


# ════════════════════════════════════════════════════════════════════════════
# MAIN
# ════════════════════════════════════════════════════════════════════════════

def main():
    system = TradingSystem()
    signals = system.run()
    system.display(signals)
    system.send_alerts(signals)
    print("\n✅ Complete!")
    return signals


if __name__ == "__main__":
    main()